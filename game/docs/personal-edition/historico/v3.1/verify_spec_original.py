#!/usr/bin/env python3
"""Verifica el original y la concatenación de los extractos literales."""
from pathlib import Path
import hashlib

DOCS = Path(__file__).resolve().parents[1] / 'docs' / 'personal-edition'
EXPECTED_SHA256 = '63318ebcd7f46c499f540f8e336e8fc1c929e6c89807f76316a69034ceeb4cee'
BLOCKS = ['OBJETIVO.md', 'DEVELOPMENT_RULES.md', 'REFERENCES.md', 'REQUIREMENTS.md', 'STARTER_EGG.md', 'GLOBAL_TEAM.md', 'FOLLOWERS.md', 'MOUNTS.md', 'FIELD_MOVES.md', 'DIFFICULTY.md', 'WILD_ENCOUNTERS.md', 'REMATCHES.md', 'HOUSING.md', 'RESIDENT_POKEMON.md', 'GARDENING.md', 'BANKING.md', 'EV_TRAINING.md', 'BREEDING.md', 'TIME_SYSTEM.md', 'WEATHER_AND_SEASONS.md', 'CUSTOMIZATION.md', 'POKEDEX.md', 'REUSABLE_TMS.md', 'REMOTE_PC.md', 'POSTGAME.md', 'TOURNAMENTS.md', 'ARCEUS_EXCLUSION.md', 'TRANSLATION.md', 'REGIONS.md', 'DOCUMENTATION_RULES.md', 'TEST_PLAN.md', 'PHASE_DELIVERABLES.md']


def main():
    try:
        master = (DOCS / 'DESIGN_MASTER.md').read_bytes()
        reconstructed = b''.join((DOCS / filename).read_bytes() for filename in BLOCKS)
    except OSError as exc:
        print(f'ERROR: {exc}')
        return 1
    if hashlib.sha256(master).hexdigest() != EXPECTED_SHA256:
        print('ERROR: el documento maestro ha cambiado respecto al original v3.1.')
        return 1
    if reconstructed != master:
        print('ERROR: los bloques no reproducen el documento maestro.')
        return 1
    print(f'OK: {len(BLOCKS)} bloques, {len(master)} bytes. Original y reconstrucción idénticos.')
    print(f'SHA-256: {EXPECTED_SHA256}')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
