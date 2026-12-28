#!/usr/bin/env python3
"""Check every original Fly landing against its compiled map inputs."""

import json
from pathlib import Path
import re

from ValidateOwMonPlacements import Layouts, check_attribute_widths, load_tileset_attributes

ROOT = Path(__file__).resolve().parents[2]


def main():
    source = (ROOT / 'src/region_map.c').read_text()
    table = source.split('static const u8 sFlyHealLocations[] =', 1)[1].split('};', 1)[0]
    sections = re.findall(r'\[(MAPSEC_\w+)\] = (HEAL_LOCATION_\w+)', table)
    sections.extend([
        ('MAPSEC_LITTLEROOT_TOWN', 'HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE'),
        ('MAPSEC_EVER_GRANDE_CITY', 'HEAL_LOCATION_EVER_GRANDE_CITY_POKEMON_LEAGUE'),
        ('MAPSEC_BATTLE_FRONTIER', 'HEAL_LOCATION_BATTLE_FRONTIER_OUTSIDE_EAST'),
    ])
    assert len(sections) == len(set(sections)) == 51
    map_sections = set()
    for path in (ROOT / 'src/data/region_map').glob('region_map_layout*.h'):
        map_sections.update(re.findall(r'MAPSEC_\w+', path.read_text()))
    # Regio is not in the tables: region_map.c adds its cell after the first visit.
    assert 'MAPSEC_PRIVATE_ISLAND' not in map_sections
    assert 'PrivateIsland_CanFlyTo()' in source
    map_sections.add('MAPSEC_PRIVATE_ISLAND')
    heals = {entry['id']: entry for entry in json.loads(
        (ROOT / 'src/data/heal_locations.json').read_text())['heal_locations']}
    maps = {}
    for path in (ROOT / 'data/maps').glob('*/map.json'):
        header = json.loads(path.read_text())
        maps[header['id']] = header
    tilesets = load_tileset_attributes()
    layouts = Layouts(tilesets, check_attribute_widths(tilesets))
    center_routes = {
        'MAPSEC_ROUTE_4_POKECENTER': 'MAPSEC_ROUTE_4',
        'MAPSEC_ROUTE_10_POKECENTER': 'MAPSEC_ROUTE_10',
    }
    for section, heal in sections:
        assert section in map_sections, section
        point = heals[heal]
        header = maps[point['map']]
        assert header['region_map_section'] == center_routes.get(section, section), heal
        tile = layouts.tile(header['layout'], point['x'], point['y'])
        assert tile is not None and tile['collision'] == 0, heal
        assert not any((event['x'], event['y']) == (point['x'], point['y'])
                       for event in header['warp_events']), heal
    print(f'{len(sections)}/{len(sections)} Fly landings match the regional maps and clear tiles')


if __name__ == '__main__':
    main()
