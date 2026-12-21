#!/usr/bin/env python3
"""Build the derived Kanto (Red/Leaf) and Johto (Ethan/Lyra) protagonist sheets.

Subtask 9.4. Kanto: Sources are the FRLG Red and Leaf overworld sheets already in the
project (graphics/object_events/pics/people/{red,leaf}). Sheets with a direct
FRLG equivalent are copied frame for frame. The four poses FRLG never drew
(Acro Bike tricks, watering, Dive and decorating) are derived from Red/Leaf's
own frames, using the matching Emerald Brendan/May pose only as a placement and
prop guide. See graphics/player_outfits/README.md.

Johto: walking, running, Mach Bike, fishing, surfing, field move, Dive and the
trainer pics come unchanged from the HnS Ethan/Lyra sheets. HnS left three poses
unfinished (Ethan's Acro Bike tricks are blank, Lyra's are Emerald May's, and both
watering/decorating sheets are Emerald Brendan/May), so those are derived from
Ethan/Lyra's own walking and Mach Bike frames in the same way as Kanto.

Run from game/: python3 tools/player_outfits/build_regional.py [kanto] [johto]
"""
import os
import numpy as np
from PIL import Image

PEOPLE = "graphics/object_events/pics/people"
OUT = os.environ.get("KANTO_OUT", "graphics/player_outfits/kanto")
JOHTO = os.environ.get("JOHTO_DIR", "graphics/player_outfits/johto")
PAIRS = (("brendan", "red", "red"), ("may", "leaf", "green"))


def load(path):
    im = Image.open(path)
    assert im.mode == "P", path
    return np.array(im), im.getpalette()[:48]


def frames(arr, w):
    return [arr[:, i * w:(i + 1) * w] for i in range(arr.shape[1] // w)]


def sheet(frs):
    return np.concatenate(frs, axis=1)


def place(fr, w, h, dx=0, dy=0):
    """Put a frame into a w x h canvas, centred horizontally, bottom aligned, then shifted."""
    out = np.zeros((h, w), np.uint8)
    fh, fw = fr.shape
    x0 = (w - fw) // 2 + dx
    y0 = h - fh + dy
    for y in range(fh):
        for x in range(fw):
            ty, tx = y0 + y, x0 + x
            if fr[y, x] and 0 <= ty < h and 0 <= tx < w:
                out[ty, tx] = fr[y, x]
    return out


def shift(fr, dx, dy):
    h, w = fr.shape
    out = np.zeros_like(fr)
    for y in range(h):
        for x in range(w):
            ty, tx = y + dy, x + dx
            if fr[y, x] and 0 <= ty < h and 0 <= tx < w:
                out[ty, tx] = fr[y, x]
    return out


def best_shift(src, dst, r=5):
    """Shift of src (same size as dst) that best matches dst's opaque mask."""
    best = (-1, 0, 0)
    dm = dst != 0
    for dy in range(-r, r + 1):
        for dx in range(-r, r + 1):
            sm = shift(src, dx, dy) != 0
            score = (sm & dm).sum() - (sm ^ dm).sum() * 0.5
            if score > best[0]:
                best = (score, dx, dy)
    return best


def colour_map(src_pal, dst_pal):
    """Nearest-colour index map from one 16-colour palette to another (0 stays 0)."""
    sp = np.array(src_pal).reshape(16, 3)
    dp = np.array(dst_pal).reshape(16, 3)
    m = [0]
    for i in range(1, 16):
        d = ((dp[1:] - sp[i]) ** 2).sum(1)
        m.append(1 + int(d.argmin()))
    return np.array(m, np.uint8)


def overlay_prop(base, em_pose, em_stand, cmap):
    """Add to `base` the pixels that the Emerald pose adds over the Emerald standing frame.

    em_stand is placed at its best alignment inside em_pose; the pixels of em_pose that
    fall outside the aligned standing silhouette (the watering can, the decoration being
    carried, extended arms) are copied onto base in base's own palette.
    """
    h, w = em_pose.shape
    st = place(em_stand, w, h)
    _, dx, dy = best_shift(st, em_pose)
    st = shift(st, dx, dy)
    out = base.copy()
    extra = (em_pose != 0) & (st == 0)
    # Keep the Red/Leaf head and cap: Emerald hair and bandana pixels never carry over.
    top = np.where(base.any(1))[0].min()
    extra[:top + 9] = False
    out[extra] = cmap[em_pose[extra]]
    return out


def lum_to_underwater(fr, pal):
    p = np.array(pal).reshape(16, 3)
    out = np.zeros_like(fr)
    for i in range(1, 16):
        r, g, b = p[i]
        l = 0.3 * r + 0.59 * g + 0.11 * b
        if l < 40:
            v = 15
        elif l < 110:
            v = 8
        elif l < 175:
            v = 5
        else:
            v = 9
        out[fr == i] = v
    return out


def build(em, frlg, prefix):
    src = f"{PEOPLE}/{frlg}/{prefix}_"
    epath = f"{PEOPLE}/{em}"
    normal, pal = load(src + "normal.png")
    bike, _ = load(src + "bike.png")
    surf, _ = load(src + "surf.png")
    item, _ = load(src + "item.png")
    e = {k: load(f"{epath}/{k}.png") for k in (
        "walking", "mach_bike", "acro_bike", "surfing", "field_move", "watering", "underwater", "decorating")}
    epal = e["walking"][1]
    cmap = colour_map(epal, pal)
    walk = frames(normal, 16)
    out = {}

    # Walking, running (first nine frames of the FRLG run sheet), Mach Bike and fishing
    # already match the Emerald layout: the game reads the FRLG sheets directly
    # (src/data/player_outfits/object_graphics.h), so they are not duplicated here.

    # Acro Bike: the first nine frames are the normal ride. Trick frames reuse the
    # Red/Leaf ride frame facing the same way, moved to where Emerald places the trick.
    rb = frames(bike, 32)
    em_mach = frames(e["mach_bike"][0], 32)
    acro = []
    for fr in frames(e["acro_bike"][0], 32):
        best = max(((best_shift(m, fr, 4), j) for j, m in enumerate(em_mach)), key=lambda t: t[0][0])
        (_, dx, dy), j = best
        acro.append(shift(rb[j], dx, dy))
    acro[:9] = rb
    out["acro_bike"] = sheet(acro)

    # Surfing / flying rider: FRLG frames 6-8 are the seated rider facing down, up, left.
    rs = frames(surf, 32)
    out["surfing"] = sheet([rs[6], rs[6], rs[7], rs[7], rs[8], rs[8]])

    # Field move: FRLG item-use frames, placed like Emerald's.
    it = frames(item, 16)
    efm = frames(e["field_move"][0], 32)
    fm = []
    for k in range(5):
        base = place(it[k], 32, 32)
        _, dx, dy = best_shift(base, efm[k], 4)
        fm.append(shift(base, dx, dy))
    out["field_move"] = sheet(fm)

    # Watering: Red/Leaf standing frame plus Emerald's can and arm pixels.
    ew = frames(e["watering"][0], 32)
    estand = frames(e["walking"][0], 16)
    wat = []
    for k, d in enumerate((0, 0, 1, 1, 2, 2)):
        base = place(walk[d], 32, 32)
        st_em = place(estand[d], 32, 32)
        _, dx, dy = best_shift(st_em, ew[k], 3)
        base = shift(base, dx, dy)
        wat.append(overlay_prop(base, ew[k], estand[d], cmap))
    out["watering"] = sheet(wat)

    # Decorating: Red/Leaf facing left plus the carried decoration.
    dec = e["decorating"][0]
    base = walk[2].copy()
    out["decorating"] = overlay_prop(base, dec, estand[2], cmap)

    # Dive: Emerald's blob and body, Red/Leaf's head and cap in the Dive ramp.
    eu = frames(e["underwater"][0], 32)
    heads = {0: rs[6], 1: rs[6], 2: rs[8], 3: rs[8]}
    under = []
    for k, fr in enumerate(eu):
        rows = np.where((fr == 9).any(1))[0]
        head_top = rows.min()
        cut = head_top + 6
        head = lum_to_underwater(heads[k], pal)
        hrows = np.where(head.any(1))[0]
        head = shift(head, 0, head_top - hrows.min())
        cols_e = np.where(fr[head_top:cut].any(0))[0]
        cols_h = np.where(head[head_top:cut].any(0))[0]
        head = shift(head, int(round(cols_e.mean() - cols_h.mean())), 0)
        new = fr.copy()
        new[:cut][fr[:cut] != 0] = 0
        new[:cut] = np.where(head[:cut] != 0, head[:cut], new[:cut])
        under.append(new)
    out["underwater"] = sheet(under)
    return out, pal, e["underwater"][1]


def build_johto(em):
    """Acro Bike tricks, watering and decorating for Ethan (brendan) / Lyra (may)."""
    d = f"{JOHTO}/{em}"
    walking, pal = load(f"{d}/walking.png")
    mach, _ = load(f"{d}/mach_bike.png")
    acro_now, _ = load(f"{d}/acro_bike.png")
    epath = f"{PEOPLE}/{em}"
    e = {k: load(f"{epath}/{k}.png") for k in ("walking", "mach_bike", "acro_bike", "watering", "decorating")}
    cmap = colour_map(e["walking"][1], pal)
    walk = frames(walking, 16)
    estand = frames(e["walking"][0], 16)
    out = {}

    jm = frames(mach, 32)
    em_mach = frames(e["mach_bike"][0], 32)
    acro = []
    for fr in frames(e["acro_bike"][0], 32):
        (_, dx, dy), j = max(((best_shift(m, fr, 4), j) for j, m in enumerate(em_mach)), key=lambda t: t[0][0])
        acro.append(shift(jm[j], dx, dy))
    acro[:9] = frames(acro_now, 32)[:9]
    out["acro_bike"] = sheet(acro)

    ew = frames(e["watering"][0], 32)
    wat = []
    for k, dd in enumerate((0, 0, 1, 1, 2, 2)):
        base = place(walk[dd], 32, 32)
        _, dx, dy = best_shift(place(estand[dd], 32, 32), ew[k], 3)
        wat.append(overlay_prop(shift(base, dx, dy), ew[k], estand[dd], cmap))
    out["watering"] = sheet(wat)
    out["decorating"] = overlay_prop(walk[2].copy(), e["decorating"][0], estand[2], cmap)
    return out, pal


def save(arr, pal, path):
    im = Image.fromarray(arr.astype(np.uint8), "P")
    im.putpalette(list(pal) + [0] * (768 - len(pal)))
    im.save(path)


def main():
    import sys
    which = sys.argv[1:] or ["kanto", "johto"]
    if "johto" in which:
        for em in ("brendan", "may"):
            out, pal = build_johto(em)
            for name, arr in out.items():
                ref = np.array(Image.open(f"{PEOPLE}/{em}/{name}.png"))
                assert arr.shape == ref.shape, (name, arr.shape, ref.shape)
                save(arr, pal, f"{JOHTO}/{em}/{name}.png")
            print("built", f"{JOHTO}/{em}")
    if "kanto" not in which:
        return
    for em, frlg, prefix in PAIRS:
        out, pal, upal = build(em, frlg, prefix)
        d = f"{OUT}/{em}"
        os.makedirs(d, exist_ok=True)
        for name, arr in out.items():
            ref = np.array(Image.open(f"{PEOPLE}/{em}/{name}.png"))
            assert arr.shape == ref.shape, (name, arr.shape, ref.shape)
            save(arr, upal if name == "underwater" else pal, f"{d}/{name}.png")
        print("built", d)


if __name__ == "__main__":
    main()
