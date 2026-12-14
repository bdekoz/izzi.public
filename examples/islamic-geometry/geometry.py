"""Model-space constructions used by the Islamic geometry study plates."""

import cmath
import math
import subprocess
from collections import defaultdict
from dataclasses import dataclass
from itertools import combinations, product

import numpy as np
from shapely import Polygon, union_all


PHI = (1 + math.sqrt(5)) / 2
PENTA_PHASE = (.071, .197, .313, -.229, -.352)
OCTA_PHASE = (.17, -.28, .37, .09)


def require(ok, message):
    if not ok:
        raise ValueError(message)


def turn(degrees):
    return cmath.rect(1, math.radians(degrees))


def xy(numbers):
    values = iter(map(float, numbers))
    return [complex(x, y) for x, y in zip(values, values, strict=True)]


def polygon(ring):
    return Polygon([(p.real, p.imag) for p in ring])


def exterior(shape):
    return [complex(x, y) for x, y in list(shape.exterior.coords)[:-1]]


def determinant(a, b):
    return (a.conjugate() * b).imag


def read_models(executable):
    records = subprocess.run([executable], check=True, text=True, stdout=subprocess.PIPE).stdout
    tiles, straps = {}, defaultdict(list)
    vertices, faces, net, hinges = defaultdict(list), defaultdict(list), {}, []
    for row in records.splitlines():
        kind, name, *values = row.split()
        if kind == 'tile':
            tiles[name] = xy(values)
        elif kind == 'strap':
            straps[name].append(xy(values))
        elif kind == 'vertex':
            vertices[name].append(list(map(float, values)))
        elif kind == 'face':
            faces[name].append(list(map(int, values)))
        elif kind == 'net':
            net[int(name)] = xy(values)
        elif kind == 'hinge':
            hinges.append(tuple(map(int, [name, *values])))
        else:
            raise ValueError(f'unknown native record {kind}')
    return tiles, straps, vertices, faces, net, hinges


# Midpoints, angles and relative placements are in units of one small tile side.
# A quadrant of Tennant's bow-tie rule is enough to generate both reflections.
DECAGON = [PHI * turn(36 * j) for j in range(10)]
HEXAGON = [0j, 1, 1 + turn(36), 1 + turn(36) + turn(72), turn(36) + turn(72), turn(72)]
BOW = [-.5 - 1j * turn(72).imag, .5 - 1j * turn(72).imag, .5 - turn(72).real,
       .5 + 1j * turn(72).imag, -.5 + 1j * turn(72).imag, -.5 + turn(72).real]
PROTOTILES = {'decagon': DECAGON, 'elongated-hexagon': HEXAGON, 'bowtie': BOW}


def girih_bowtie():
    quadrant = [('decagon', DECAGON)]
    # (neighbor in this list, shared side of neighbor, new tile, its shared side).
    # Walk from the central decagon to the left shoulder and the top corner.
    joins = [(0, 5, 'elongated-hexagon', 2), (0, 6, 'bowtie', 0), (0, 7, 'decagon', 0),
             (2, 3, 'decagon', 0), (3, 4, 'elongated-hexagon', 2), (3, 5, 'bowtie', 0),
             (4, 6, 'elongated-hexagon', 2), (4, 7, 'bowtie', 0), (6, 3, 'decagon', 0),
             (7, 3, 'elongated-hexagon', 2), (7, 4, 'bowtie', 2), (10, 0, 'elongated-hexagon', 5)]
    for neighbor, shared, kind, side in joins:
        known = quadrant[neighbor][1]
        a, b = known[shared], known[(shared + 1) % len(known)]
        proto = PROTOTILES[kind]
        start, end = proto[side], proto[(side + 1) % len(proto)]
        rotation = (a - b) / (end - start)
        quadrant.append((kind, [b + rotation * (p - start) for p in proto]))
    tiles = {}
    for kind, ring in quadrant:
        for sx, sy in product((1, -1), repeat=2):
            reflected = [complex(sx * p.real, sy * p.imag) for p in ring]
            key = tuple(sorted((round(p.real, 8), round(p.imag, 8)) for p in reflected))
            tiles.setdefault(key, (kind, reflected))
    parent = polygon([p * (2 * PHI**3) for p in BOW])
    return parent, list(tiles.values())


def placed_straps(source, strokes, target):
    """Register Izzi's unit tile and its ink, allowing cyclic indexing and reflection."""
    reflect = polygon(source).exterior.is_ccw != polygon(target).exterior.is_ccw
    def orient(p):
        return p.conjugate() if reflect else p
    source = [orient(p) for p in source]
    for i, a in enumerate(target):
        scale = (target[(i + 1) % len(target)] - a) / (source[1] - source[0])
        def place(p):
            return a + (p - source[0]) * scale
        if all(abs(place(p) - target[(i + j) % len(target)]) < 1e-7 for j, p in enumerate(source)):
            return [[place(orient(p)) for p in segment] for segment in strokes]
    raise ValueError('girih decoration and tile ring have different shapes')


@dataclass
class Rhomb:
    families: tuple
    lines: tuple
    addresses: tuple
    ring: list
    shape: Polygon
    kind: str


def multigrid(window, phase=PENTA_PHASE):
    """Dual of a regular five- or four-grid. Return whole tiles touching the window."""
    n = len(phase)
    require(n in (4, 5) and all(math.isfinite(v) for v in phase), 'invalid grid phases')
    if n == 5:
        require(abs(sum(phase)) < 1e-10, 'this Penrose construction uses zero-sum phases')
    directions = [turn((72 if n == 5 else 45) * i) for i in range(n)]
    # The dual point is (n/2) z plus the projected phases and rounding errors.
    # A vertex of a unit rhomb touching the window is within two units of it.
    radius = max(abs(v) for v in exterior(window.envelope))
    limit = math.ceil(2 * (radius + 2 + n + sum(map(abs, phase))) / n + max(map(abs, phase)))
    answer = []
    for i, j in combinations(range(n), 2):
        u, v = directions[i], directions[j]
        den = determinant(u, v)
        for k, l in product(range(-limit, limit + 1), repeat=2):
            # z·u = k - phase[i], z·v = l - phase[j].
            z = 1j * ((l - phase[j]) * u - (k - phase[i]) * v) / den
            strips = [(z.conjugate() * d).real + offset for d, offset in zip(directions, phase)]
            require(all(abs(x - round(x)) > 1e-9 for h, x in enumerate(strips) if h not in (i, j)),
                    'three grid lines meet at one crossing')
            address = list(map(math.ceil, strips))
            corners = []
            for di, dj in ((0, 0), (1, 0), (1, 1), (0, 1)):
                address[i], address[j] = k + di, l + dj
                corners.append(tuple(address))
            ring = [sum(a * d for a, d in zip(corner, directions)) for corner in corners]
            shape = polygon(ring)
            if shape.intersects(window) and shape.intersection(window).area > 1e-10:
                cosine = abs((u.conjugate() * v).real)
                kind = ('thick' if cosine < .5 else 'thin') if n == 5 else ('square' if cosine < .5 else 'rhomb')
                answer.append(Rhomb((i, j), (k, l), tuple(corners), ring, shape, kind))
    return answer


def barycentric(p, triangle):
    a, b, c = triangle
    area = determinant(b - a, c - a)
    u = determinant(p - a, c - a) / area
    v = determinant(b - a, p - a) / area
    return np.array([1 - u - v, u, v])


def camera(direction):
    normal = np.asarray(direction) / np.linalg.norm(direction)
    guide = [0, 1, 0] if abs(normal[1]) < .9 else [0, 0, 1]
    right = np.cross(guide, normal)
    right /= np.linalg.norm(right)
    up = np.cross(normal, right)
    def project(point):
        return complex(np.dot(point, right), -np.dot(point, up))
    return normal, project


def face_field(vertices, faces, net, hinges):
    all_points = [p for ring in net.values() for p in ring]
    center = sum(all_points) / len(all_points)
    scale = 4.3 * turn(11) / abs(net[0][1] - net[0][0])
    sheet = {i: [(p - center) * scale for p in ring] for i, ring in net.items()}
    regions = [polygon(sheet[i]) for i in range(len(faces))]
    rhombs = multigrid(union_all(regions).envelope)
    pieces = defaultdict(list)
    # Each side signature maps a tile address to the interval it owns on the edge.
    sides = defaultdict(dict)
    for i, (face, region) in enumerate(zip(faces, regions)):
        for tile in rhombs:
            if not tile.shape.intersects(region):
                continue
            cut = tile.shape.intersection(region)
            if cut.area < 1e-10:
                continue
            ring = exterior(cut)
            pieces[i].append((tile, ring))
            for j, first in enumerate(face):
                other = (j + 1) % len(face)
                second = face[other]
                a, b = sheet[i][j], sheet[i][other]
                if first > second:
                    a, b = b, a
                edge = tuple(sorted((first, second)))
                coords = [(p - a) / (b - a) for p in ring]
                on_edge = [z.real for z in coords if abs(z.imag) < 1e-8]
                if on_edge and max(on_edge) - min(on_edge) > 1e-8:
                    signature = sides[edge].setdefault(i, {})
                    signature[tile.addresses[0], tile.families] = (min(on_edge), max(on_edge))
        require(abs(sum(polygon(ring).area for _, ring in pieces[i]) - region.area) < 1e-7,
                f'incomplete tile cover on face {i}')
    hinge_edges = {tuple(sorted((a, b))) for _, _, a, b in hinges}
    require(len(sides) == 30 and len(hinge_edges) == 19, 'unexpected icosahedron topology')
    matches = set()
    for edge, owners in sides.items():
        require(len(owners) == 2, 'mesh edge must have two incident faces')
        one, two = owners.values()
        for signature in (one, two):
            intervals = sorted(signature.values())
            require(np.allclose([0, *(end for _, end in intervals)],
                                [*(start for start, _ in intervals), 1], rtol=0, atol=1e-8),
                    'edge intervals must partition the edge')
        if one.keys() == two.keys() and all(np.allclose(one[k], two[k], rtol=0, atol=1e-8) for k in one):
            matches.add(edge)
        # Recover both folded endpoints of every edge interval using the face's own basis.
        for face_id, signature in owners.items():
            face = faces[face_id]
            a, b = [sheet[face_id][face.index(v)] for v in edge]
            for interval in signature.values():
                for t in interval:
                    folded = barycentric(a + t * (b - a), sheet[face_id]) @ vertices[face]
                    expected = (1 - t) * vertices[edge[0]] + t * vertices[edge[1]]
                    require(np.linalg.norm(folded - expected) < 1e-8, 'edge moved on folding')
    require(hinge_edges <= matches, 'pattern mismatch at an uncut hinge')
    return sheet, pieces, sides, matches


def fibonacci_word(depth):
    word = 'L'
    for _ in range(depth):
        word = ''.join('LS' if letter == 'L' else 'L' for letter in word)
    return word


def frieze_intervals(word, equal=False):
    """Open interval endpoints in units of one short Fibonacci tile."""
    edges = [0.0]
    for letter in word:
        require(letter in 'LS', 'expected a long or short interval')
        edges.append(edges[-1] + (1 if equal or letter == 'S' else PHI))
    return edges


@dataclass
class PinwheelTile:
    tile_id: str
    parent_id: str | None
    ring: list

    @property
    def hand(self):
        a, b, c = self.ring
        return 1 if determinant(b - a, c - a) > 0 else -1


def pinwheel_tiles(depth):
    # Each tuple starts at the right angle, then visits the long and short leg tips.
    # The inflated parent (0, 4+2i, -1+2i) has horizontal hypotenuse of length 5.
    rule = [(2j, 0j, -1+2j), (1j, 2+1j, 0j), (2+2j, 4+2j, 2+1j),
            (1j, 2+1j, 2j), (2+2j, 2j, 2+1j)]
    local = [[z / (2+1j) for z in child] for child in rule]
    triangles = [PinwheelTile("root", None, [0j, 2+0j, 1j])]
    for _ in range(depth):
        children = []
        for tile in triangles:
            right, long, short = tile.ring
            for i, child in enumerate(local):
                ring = [right + z.real * (long - right) / 2 + z.imag * (short - right) for z in child]
                children.append(PinwheelTile(f'{tile.tile_id}-{i}', tile.tile_id, ring))
        triangles = children
    return triangles


def pinwheel(depth):
    return [tile.ring for tile in pinwheel_tiles(depth)]
