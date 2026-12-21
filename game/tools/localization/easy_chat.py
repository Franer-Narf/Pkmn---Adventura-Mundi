"""Ordena en español las palabras de la charla fácil.

Las fuentes guardan tres órdenes alfabéticos escritos a mano para el inglés: el de cada grupo
(`.alphabeticalOrder`), el de los dos grupos de movimientos y el índice por letras. `reorder()`
los recalcula a partir de las traducciones; los identificadores que guarda la partida no cambian.
"""
import re
import unicodedata

FOLDER = "src/data/easy_chat/"
BY_LETTER = FOLDER + "easy_chat_words_by_letter.h"
MOVES = (FOLDER + "easy_chat_group_move_1.h", FOLDER + "easy_chat_group_move_2.h")
MAX_WORDS = 270  # EC_MAX_WORDS_IN_GROUP
ENTRY = re.compile(r"\[EC_INDEX\((\w+)\)\] =\n.*?\.alphabeticalOrder = EC_INDEX\((\w+)\)", re.S)
LETTER = re.compile(r"(const u16 gEasyChatWordsByLetter_(Others|[A-Z])\[\] = \{\n)(.*?)(\};)", re.S)


def sort_key(text):
    """Orden del diccionario: sin tildes ni signos y con la ñ detrás de la n."""
    plain = unicodedata.normalize("NFD", text.lower().replace("ñ", "n\uffff"))
    return "".join(c for c in plain if c.isalnum() or c == "\uffff"), text


def letter_of(text):
    key = sort_key(text)[0]
    if not key or not text.lstrip("¡¿")[:1].isalpha():
        return "Others"
    return key[0].upper()


def reorder(read, spanish, english):
    """Devuelve {ruta: contenido} de los archivos de charla fácil ordenados.

    `read(ruta)` entrega el archivo ya traducido; `spanish` y `english` son textos por identificador.
    """
    def text(key):
        return spanish.get(key) or english[key].text

    result, words = {}, {}
    for key in english:
        match = re.match(re.escape(FOLDER) + r"\w+\.h::\w+\[EC_INDEX\((\w+)\)\]\.text$", key)
        if match:
            words[match[1]] = text(key)
    for path in sorted({key.split("::")[0] for key in english if key.startswith(FOLDER)}):
        body = read(path)
        entries = ENTRY.findall(body)
        if not entries:
            continue
        names = [name for name, _ in entries]
        if sorted(names) != sorted(order for _, order in entries):
            raise ValueError(f"{path}: el orden alfabético no contiene las mismas palabras que el grupo")
        order = iter(sorted(names, key=lambda name: sort_key(words[name])))
        result[path] = re.sub(r"(\.alphabeticalOrder = EC_INDEX\()\w+", lambda m: m[1] + next(order), body)

    def move(name):
        return text(f"src/data/moves_info.h::gMovesInfo[MOVE_{name}].name")

    for path in MOVES:
        body = read(path)
        names = re.findall(r"^    MOVE_(\w+),$", body, re.M)
        order = iter(sorted(names, key=lambda name: sort_key(move(name))))
        result[path] = re.sub(r"^    MOVE_\w+,$", lambda _: f"    MOVE_{next(order)},", body, flags=re.M)

    def label(word):
        call = re.match(r"EC_(POKEMON|POKEMON_NATIONAL|MOVE|MOVE2)\((\w+)\)$", word)
        if not call:
            return words[word]
        if call[1].startswith("MOVE"):
            return move(call[2])
        return call[2].replace("_", " ")  # Los nombres de especie no cambian.

    body = read(BY_LETTER)
    groups = {}
    for _, _, lines, _ in LETTER.findall(body):
        # Cada elemento es una palabra o el nombre de una especie que está en los dos grupos.
        for block in re.findall(r"    DOUBLE_SPECIES_NAME\n    \S+\n    \S+\n|    \S+\n", lines):
            word = block.split("\n")[-2].strip().rstrip(",")
            name = label(word)
            groups.setdefault(letter_of(name), []).append((sort_key(name), block))

    def fill(match):
        blocks = [block for _, block in sorted(groups.pop(match[2], []))]
        size = sum(block.count("\n") for block in blocks)
        if size > MAX_WORDS:
            raise ValueError(f"charla fácil: {size} palabras con {match[2]}; el máximo es {MAX_WORDS}")
        return match[1] + "".join(blocks) + match[4]

    result[BY_LETTER] = LETTER.sub(fill, body)
    if groups:
        raise ValueError(f"charla fácil: letras sin grupo {sorted(groups)}")
    return result
