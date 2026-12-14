"""Independent checks for the finite study examples. Run with python3 -m unittest discover."""

import math
import unittest
from collections import Counter, defaultdict
from xml.etree import ElementTree as ET

from shapely import Point, box, union_all

from fieldwork import grille, rosette
from geometry import (OCTA_PHASE, PENTA_PHASE, PHI, determinant, fibonacci_word, frieze_intervals, girih_bowtie,
                      multigrid, pinwheel, pinwheel_tiles, polygon, turn)


def path_points(path):
    return [complex(*map(float, pair.split(',')))
            for pair in path.get('d').removeprefix('M').removesuffix(' Z').split(' L')]


class StudyGeometry(unittest.TestCase):
    def test_marrakech_radial_divisions(self):
        image = ET.Element('g')
        rosette(image, 0j)
        *petals, center = map(path_points, image.findall('path'))
        self.assertEqual(len(petals), 16)
        self.assertEqual(len(center), 32)
        for i, petal in enumerate(petals):
            expected = [p * turn(22.5*i) for p in petals[0]]
            self.assertLess(max(abs(p-q) for p,q in zip(petal,expected,strict=True)), 2e-5)

    def test_cordoba_grille_period_and_ownership(self):
        image = ET.Element('g')
        grille(image, 4, 4)
        curves, bars, bridges = {}, [], []
        for path in map(path_points, image.findall('path')):
            a, b = path[0], path[-1]
            if len(path) > 2:
                mid = (a+b)/2
                self.assertNotIn(mid, curves)
                curves[mid] = path[len(path)//2]-mid
            elif abs(b-a) > .9:
                bars.append((a,b))
            else:
                bridges.append((a,b))
        self.assertEqual(len(set(bars)), 40)
        self.assertEqual(len(bars), 40)
        self.assertEqual(len(curves), 40)
        self.assertEqual(len(bridges), 16)
        for mid, bulge in curves.items():
            for shift in (1, 1j, 1+1j, 2, 2j):
                if mid+shift in curves:
                    expected = -bulge if shift in (1,1j) else bulge
                    self.assertAlmostEqual(abs(curves[mid+shift]-expected), 0, places=8)

    def test_girih_parent_and_boundary_children(self):
        parent, tiles = girih_bowtie()
        fractions = Counter()
        parts = []
        for kind, ring in tiles:
            for p,q in zip(ring, ring[1:]+ring[:1]):
                self.assertAlmostEqual(abs(p-q), 1, places=9)
            tile = polygon(ring)
            part = tile.intersection(parent)
            parts.append(part)
            fractions[kind] += part.area/tile.area
        for kind, weight in {'decagon':6, 'elongated-hexagon':14, 'bowtie':14}.items():
            self.assertAlmostEqual(fractions[kind], weight)
        self.assertEqual(len(tiles), 43)
        self.assertAlmostEqual(parent.length, 6*2*PHI**3)
        self.assertLess(parent.symmetric_difference(union_all(parts)).area, 1e-8)
        self.assertAlmostEqual(sum(p.area for p in parts), parent.area)

    def test_rhomb_shape_edge_incidence_and_strip_addresses(self):
        window = box(-4,-3,4,3)
        for phases, kinds in ((PENTA_PHASE, {'thick':72, 'thin':36}), (OCTA_PHASE, {'square':90, 'rhomb':45})):
            with self.subTest(phases=phases):
                tiles = multigrid(window, phases)
                self.assertEqual({tile.kind for tile in tiles}, set(kinds))
                positions, owners = {}, defaultdict(list)
                for t in tiles:
                    sides = [t.ring[(i+1)%4]-v for i,v in enumerate(t.ring)]
                    self.assertTrue(all(abs(abs(s)-1)<1e-10 for s in sides))
                    self.assertAlmostEqual(t.shape.area, math.sin(math.radians(kinds[t.kind])))
                    for i, address in enumerate(t.addresses):
                        self.assertEqual(positions.setdefault(address,t.ring[i]), t.ring[i])
                        if len(phases)==5:
                            self.assertIn(sum(address), (1,2,3,4))
                        edge = tuple(sorted((address,t.addresses[(i+1)%4])))
                        owners[edge].append(t)
                for (first, second), adjacent in owners.items():
                    self.assertLessEqual(len(adjacent),2)
                    mid = (positions[first]+positions[second])/2
                    if window.contains(Point(mid.real,mid.imag)):
                        self.assertEqual(len(adjacent),2)
                parts = [t.shape.intersection(window) for t in tiles]
                self.assertAlmostEqual(sum(p.area for p in parts), window.area)
                self.assertLess(window.difference(union_all(parts)).area, 1e-8)

    def test_enlarging_window_keeps_tile_ids(self):
        small = box(6.1, -2.3, 9.6, .4)
        large = box(5, -4, 11, 2)
        def addresses(tiles):
            return {t.addresses: t.ring for t in tiles if t.shape.intersection(small).area>1e-10}
        self.assertEqual(addresses(multigrid(small)), addresses(multigrid(large)))

    def test_invalid_grids(self):
        for phase in ((0,0,0,0,0), (.1,)*5, (0,0,math.nan,0), (0,0,0)):
            with self.subTest(phase=phase), self.assertRaises(ValueError):
                multigrid(box(-1,-1,1,1),phase)

    def test_substitution_examples(self):
        self.assertEqual(fibonacci_word(5), 'LSLLSLSLLSLLS')
        self.assertAlmostEqual(sum(PHI if c=='L' else 1 for c in fibonacci_word(5)), PHI**6)
        word = fibonacci_word(5)
        equal = frieze_intervals(word, equal=True)
        self.assertEqual(equal, list(range(14)))
        spaced = frieze_intervals(word)
        self.assertEqual(Counter(round(b-a, 8) for a,b in zip(spaced,spaced[1:])), {round(PHI,8):8, 1:5})
        leaves = pinwheel_tiles(3)
        self.assertEqual(len({tile.tile_id for tile in leaves}), 125)
        self.assertEqual(set(Counter(tile.parent_id for tile in leaves).values()), {5})
        parent = polygon([0j,2+0j,1j])
        for depth in range(4):
            tiles = pinwheel(depth)
            self.assertEqual(len(tiles),5**depth)
            orientations = Counter()
            for a,b,c in tiles:
                self.assertAlmostEqual(abs(b-a),2*5**(-depth/2))
                self.assertAlmostEqual(abs(c-a),5**(-depth/2))
                self.assertAlmostEqual(((b-a).conjugate()*(c-a)).real,0)
                orientations[determinant(b-a,c-a)>0] += 1
            if depth==1:
                self.assertEqual(orientations,{True:2,False:3})
            polygons = [polygon(t) for t in tiles]
            self.assertLess(parent.symmetric_difference(union_all(polygons)).area,1e-8)
            self.assertAlmostEqual(sum(p.area for p in polygons),parent.area)


if __name__ == '__main__':
    unittest.main()
