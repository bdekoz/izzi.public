#!/usr/bin/env python3
"""Draw and verify the Islamic geometry study. See docs/generative/patterns/islamic-geometry.md."""

import argparse
import math
from collections import Counter, defaultdict
from pathlib import Path

import numpy as np
from shapely import LineString, box, union_all

from drawing import (BLUE, CLAY, GOLD, GUIDE, INK, PALE, PAPER, SAND, TEAL,
                     add, dot, face, fmt, line, padded, plate, rect, save, text, view)
from geometry import (OCTA_PHASE, PENTA_PHASE, PHI, barycentric, camera, determinant,
                      exterior, face_field, fibonacci_word, frieze_intervals, girih_bowtie, multigrid, pinwheel_tiles,
                      placed_straps, polygon, read_models, require, turn)

ASSETS = Path(__file__).resolve().parents[2] / 'docs/generative/patterns/islamic-geometry'
TILE_INK = {'decagon': PALE, 'elongated-hexagon': GOLD, 'bowtie': BLUE}
RHOMB_INK = {'thick': PALE, 'thin': GOLD, 'square': SAND, 'rhomb': TEAL}


def check_cover(parent, shapes):
    merged = union_all(shapes)
    require(parent.symmetric_difference(merged).area < 1e-7, 'gap or spill in the patch')
    require(abs(sum(g.area for g in shapes) - merged.area) < 1e-7, 'overlap in the patch')


def girih_plate(tiles, straps, output):
    parent, children = girih_bowtie()
    border = exterior(parent)
    sheet = plate('A two-scale girih bow tie', 'The large tile, its 43 full or clipped child tiles and their registered strapwork.', height=470)
    frames = [(30, 52, 290, 342), (396, 52, 290, 342), (757, 52, 290, 342)]
    names = ('Parent bow tie', 'One subdivision', 'Both scales of strapwork')
    bounds = padded(border, .035)
    panels = []
    for frame, name in zip(frames, names):
        text(sheet, frame[0], 35, name, size=20, bold=True)
        panels.append(view(sheet, frame, bounds))
    coarse = placed_straps(tiles['bowtie'], straps['bowtie'], border)
    face(panels[0], border, SAND, INK, .055)
    for segment in coarse:
        line(panels[0], segment, TEAL, .14)
    shapes, fractions = [], Counter()
    # Test both directions at each matched midpoint, including reflected child tiles.
    ports = defaultdict(list)
    defs = add(panels[2], 'defs')
    mask = add(defs, 'clipPath', id='parent-bowtie')
    face(mask, border, INK, 'none')
    fine = add(panels[2], 'g', clip_path='url(#parent-bowtie)')
    face(fine, border, INK, 'none')
    for kind, ring in children:
        whole = polygon(ring)
        part = whole.intersection(parent)
        shapes.append(part)
        f = part.area / whole.area
        require(min(abs(f-1), abs(f-.5)) < 1e-8, 'unrecognized boundary fraction')
        fractions[kind, round(2*f)] += 1
        face(panels[1], exterior(part), TILE_INK[kind], PAPER, .046)
        ink = placed_straps(tiles[kind], straps[kind], ring)
        for a, b in ink:
            line(fine, [a, b], SAND, .046)
        for a, b in zip(ring, ring[1:]+ring[:1]):
            mid = (a+b)/2
            rays = [end-start for start, end in ink if abs(start-mid) < 1e-7]
            require(len(rays) == 2, 'missing child edge port')
            angles = sorted(round(math.degrees(np.angle(v/(b-a))) % 180, 5) for v in rays)
            require(angles == [54, 126], 'native contact angle changed')
            edge = tuple(sorted((round(v.real,7), round(v.imag,7)) for v in (a,b)))
            ports[edge].append([r/abs(r) for r in rays])
    require(all(len(v) <= 2 for v in ports.values()), 'non-manifold tile join')
    for rays in ports.values():
        if len(rays) == 2:
            require(all(min(abs(v+w) for w in rays[1]) < 1e-7 for v in rays[0]), 'broken strap at a shared edge')
    check_cover(parent, shapes)
    expected = {('decagon',2):3, ('decagon',1):6, ('bowtie',2):14,
                ('elongated-hexagon',2):8, ('elongated-hexagon',1):12}
    require(fractions == expected, 'bow-tie rule inventory differs')
    for segment in coarse:
        line(panels[2], segment, INK, .30)
    for segment in coarse:
        line(panels[2], segment, GOLD, .17)
    for panel in panels[1:]:
        line(panel, border, INK, .072, close=True)
    for x, color, name in [(32, PALE, 'Decagon'), (223, GOLD, 'Elongated hexagon'), (507, BLUE, 'Bow tie')]:
        rect(sheet, x, 427, 20, 13, color)
        text(sheet, x+29, 440, name)
    text(sheet, 742, 440, 'Gold follows the parent’s ports.', size=15)
    save(sheet, output/'girih.svg')


def strap_paths(ring):
    # One cubic per corner. At each midpoint the neighboring tiles supply opposite rays.
    if not polygon(ring).exterior.is_ccw:
        ring = ring[::-1]
    steps = [ring[(i+1)%4]-p for i,p in enumerate(ring)]
    mid = [p+d/2 for p,d in zip(ring,steps)]
    reach = .25 * abs(determinant(steps[0],steps[1]))
    return [[mid[i], mid[i]+reach*steps[i]*turn(54), mid[j]+reach*steps[j]*turn(126), mid[j]]
            for i,j in ((0,1),(1,2),(2,3),(3,0))]


def pentagrid_plate(vertices, faces, output):
    window = box(-4,-3,4,3)
    tiles = multigrid(window)
    counts = Counter(t.kind for t in tiles)
    require(counts == {'thick': 48, 'thin': 31}, 'unexpected Penrose window inventory')
    check_cover(window, [t.shape.intersection(window) for t in tiles])
    sheet = plate('Five grid directions, two rhombi and a projected solid',
                  'A highlighted grid line becomes a ribbon of rhombi. The same tiles carry edge-matched ink. A separate panel shows a fivefold view of the triacontahedron.', height=652)
    frames = [(24,46,485,245), (565,46,485,245), (24,377,485,245), (565,377,485,245)]
    for (x,y,_,_), label in zip(frames, ['Five line families', 'A grid line becomes a ribbon',
                                          'Midpoint straps on the same field', 'Fivefold view of the triacontahedron']):
        text(sheet, x, y-15, label, size=20, bold=True)
    raw = view(sheet, frames[0], (-1.6,-1.2,1.6,1.2), SAND)
    cols = (TEAL, '#866d92', BLUE, INK, '#846833')
    for j, offset in enumerate(PENTA_PHASE):
        u = turn(72*j)
        for k in range(-3,4):
            z = (k-offset)*u
            line(raw, [z-5j*u,z+5j*u], cols[j], .013)
    x0 = -PENTA_PHASE[0]
    line(raw, [x0-2j,x0+2j], CLAY, .041)
    ribbon = view(sheet, frames[1], window.bounds, PAPER)
    ornament = view(sheet, frames[2], window.bounds, INK)
    paired = defaultdict(list)
    for tile in tiles:
        marked = 0 in tile.families and tile.lines[tile.families.index(0)] == 0
        face(ribbon, tile.ring, CLAY if marked else RHOMB_INK[tile.kind], PAPER, .028)
        for path in strap_paths(tile.ring):
            region = tile.shape.buffer(1e-8)
            require(region.covers(LineString([(p.real,p.imag) for p in path])), 'strap controls leave rhomb')
            coords = [f'{fmt(p.real)} {fmt(p.imag)}' for p in path]
            data = 'M' + coords[0] + ' C' + ' '.join(coords[1:])
            add(ornament, 'path', d=data, fill='none', stroke=GOLD if marked else PALE,
                stroke_width='.045', stroke_linecap='round')
            for p, v in ((path[0], path[1]-path[0]), (path[-1], path[-2]-path[-1])):
                paired[round(p.real,8), round(p.imag,8)].append(v/abs(v))
    for rays in paired.values():
        require(len(rays) in (2,4), 'wrong number of rhomb port rays')
        if len(rays)==4:
            require(all(min(abs(ray+w) for w in rays) < 1e-8 for ray in rays), 'rhomb port tangent mismatch')
    text(sheet, 24, 316, 'Red marks line 0 in the first family.', size=15)
    text(sheet, 565, 316, 'The red tiles share parallel edges.', size=15)
    name = 'rhombic-triacontahedron'
    points = np.array(vertices[name]); rings = faces[name]
    degree = Counter(v for f in rings for v in f)
    axis = next(v for v in sorted(degree) if degree[v]==5)
    normal, project = camera(points[axis]); projected = [project(p) for p in points]
    solid = view(sheet, frames[3], padded(projected,.03))
    require(len(rings) == 30, 'triacontahedron face count differs')
    for f in rings:
        a,b,c,d = points[f]
        short, long = sorted((np.linalg.norm(c-a), np.linalg.norm(d-b)))
        require(abs(long/short-PHI) < 1e-8, 'expected a golden rhomb on the solid')
        n = np.cross(b-a,c-a)
        if np.dot(n,normal) > 1e-8:
            cosine = np.dot(n,normal)/np.linalg.norm(n)
            face(solid, [projected[i] for i in f], TEAL if cosine>.75 else PALE if cosine>.4 else SAND, INK,.012)
    dot(solid, projected[axis], .027, CLAY)
    save(sheet, output/'pentagrid.svg')
    return counts


def fuller_plate(vertices, faces, net, hinges, output):
    points = np.array(vertices['icosahedron']); rings = faces['icosahedron']
    sheet, pieces, sides, matches = face_field(points, rings, net, hinges)
    fragments = sum(len(face_pieces) for face_pieces in pieces.values())
    require(len(matches) == 19 and fragments == 416, 'Fuller plate fixture differs')
    _, _, v0, v1 = hinges[0]
    hinge = tuple(sorted((v0,v1)))
    cut = next(e for e in sorted(sides) if e not in matches and set(e).intersection(hinge))
    drawing = plate('An aperiodic field on an icosahedron net',
                    'All twenty faces carry a clipped Penrose field. The edge rulers pair the same physical edge before and after folding.', height=553)
    text(drawing, 23,32,'Unfolded faces',size=21,bold=True)
    text(drawing, 649,32,'Folded along the same hinges',size=21,bold=True)
    net_points = [p for ring in sheet.values() for p in ring]
    # Rotate the sheet on the page about its center to fit its longest axis.
    xy = np.array([[p.real,p.imag] for p in net_points])
    _, axes = np.linalg.eigh(np.cov(xy.T))
    axis = complex(*axes[:,-1])
    paper_rotation = (axis if axis.real>0 else -axis).conjugate()
    flat = view(drawing, (17,49,596,307), padded([p*paper_rotation for p in net_points],.015))
    normal, project = camera(1.25*points[v0]+points[v1]+.17*points[cut[1]])
    spatial = view(drawing, (648,44,381,311), padded([project(p) for p in points],.02))
    for i, ring in enumerate(rings):
        xyz = points[ring]; a,b,c = xyz
        visible = np.dot(np.cross(b-a,c-a),normal)>1e-9
        for tile, fragment in pieces[i]:
            color = RHOMB_INK[tile.kind]
            face(flat, [p*paper_rotation for p in fragment], color, PAPER, .024)
            if visible:
                folded = [project(barycentric(p,sheet[i])@xyz) for p in fragment]
                face(spatial, folded, color, PAPER, .006)
        line(flat, [p*paper_rotation for p in sheet[i]], INK, .063, close=True)
        if visible:
            away = np.cross(b-a,c-a)
            shade = .12*(1-np.dot(away/np.linalg.norm(away),[0,1,0]))
            face(spatial,[project(p) for p in xyz],INK,'none',fill_opacity=fmt(shade))
            line(spatial,[project(p) for p in xyz],INK,.016,close=True)
    for edge, color in ((cut,BLUE),(hinge,CLAY)):
        for i in sides[edge]:
            line(flat,[sheet[i][rings[i].index(v)]*paper_rotation for v in edge],color,.16)
        line(spatial,[project(points[v]) for v in edge],color,.038)
    for x,edge,name,color in ((28,hinge,'Hinge',CLAY), (558,cut,'Cut',BLUE)):
        text(drawing,x,388,f'{name}  ·  vertices {edge[0]} to {edge[1]}',size=18,color=color,bold=True)
        for j,(i,signature) in enumerate(sides[edge].items()):
            y = 417 + 38*j
            text(drawing,x,y+13,f'Face {i}',size=15)
            for key,(start,end) in signature.items():
                tile = next(t for t,_ in pieces[i] if (t.addresses[0],t.families)==key)
                l = 378
                rect(drawing,x+76+start*l,y,(end-start)*l,17,RHOMB_INK[tile.kind])
                line(drawing,[complex(x+76+start*l,y),complex(x+76+start*l,y+17)],INK,1.3)
            line(drawing,[complex(x+454,y),complex(x+454,y+17)],INK,1.3)
        text(drawing,x+74,509,'0',size=13);text(drawing,x+447,509,'1',size=13)
    text(drawing,28,534,'Each tick is a tile boundary. Both rulers read from the lower vertex ID toward the higher one.',size=15)
    save(drawing, output/'fuller.svg')
    return len(matches), len(sides)-len(matches), fragments, hinge, cut


def extension_plate(output):
    from fieldwork import merlon

    drawing = plate('Three related pattern families',
                    'Ammann–Beenker rhombs, a Fibonacci border, pinwheel triangles and two open Granada friezes.',
                    height=448)
    for x,label in ((20,'Ammann–Beenker'),(381,'Fibonacci border'),(742,'Pinwheel triangles')):
        text(drawing,x,34,label,size=21,bold=True)
    win = box(-3.3,-2.55,3.3,2.55)
    octa = multigrid(win,OCTA_PHASE)
    check_cover(win,[t.shape.intersection(win) for t in octa])
    panel = view(drawing,(20,65,320,208),win.bounds)
    for t in octa:
        face(panel,t.ring,RHOMB_INK[t.kind],INK,.02)
    for d in range(6):
        word = fibonacci_word(d)
        span = sum(PHI if ch=='L' else 1 for ch in word)
        x = 398; y = 64+35*d
        text(drawing,378,y+13,str(d),size=13)
        for ch in word:
            width = (PHI if ch=='L' else 1)*296/span
            rect(drawing,x,y,width,19,BLUE if ch=='L' else GOLD)
            line(drawing,[complex(x,y),complex(x,y+19)],PAPER,1.4)
            x += width
    triangles = pinwheel_tiles(3)
    check_cover(polygon([0j,2+0j,1j]),[polygon(t.ring) for t in triangles])
    require(len(triangles)==125 and Counter(fibonacci_word(5))=={'L':8,'S':5}, 'substitution count differs')
    panel = view(drawing,(738,65,318,208),(-.04,-1.04,2.04,.04))
    for tile in triangles:
        color = CLAY if tile.hand > 0 else SAND
        face(panel,[p.conjugate() for p in tile.ring],color,INK,.006,
             data_tile_id=tile.tile_id,data_parent_id=tile.parent_id,data_hand=tile.hand)
    text(drawing,20,298,'Square and 45° rhomb',size=15)
    text(drawing,379,298,'Blue is long. Gold is short.',size=15)
    text(drawing,740,298,'Two hands of one triangle',size=15)
    word = fibonacci_word(5)
    for y, label, equal in [(352, 'Equal intervals', True), (414, 'Fibonacci intervals', False)]:
        text(drawing,20,y+5,label,size=17,bold=True)
        edges = frieze_intervals(word, equal)
        xs = [226 + 820*t/edges[-1] for t in edges]
        line(drawing,[complex(xs[0],y+19),complex(xs[-1],y+19)],TEAL,2)
        for x in xs:
            line(drawing,[complex(x,y+17),complex(x,y+24)],TEAL,1.5)
        for a,b in zip(xs,xs[1:]):
            slot = add(drawing,'g',transform=f'translate({fmt((a+b)/2)} {y}) scale(30)')
            merlon(slot,0j)
    save(drawing,output/'extensions.svg')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--models',type=Path,required=True,help='compiled izzi_islamic_geometry_models example')
    parser.add_argument('--out',type=Path,required=True,help='output directory for the study plates')
    parser.add_argument('--photos',type=Path,help='optional 2007 photo archive root for the three city plates')
    args = parser.parse_args()
    tiles, straps, vertices, faces, net, hinges = read_models(args.models.resolve())
    args.out.mkdir(parents=True,exist_ok=True)
    if args.photos:
        from fieldwork import fieldwork
        fieldwork(ASSETS/'sources.tsv',args.photos,args.out)
    girih_plate(tiles,straps,args.out)
    counts = pentagrid_plate(vertices,faces,args.out)
    matched, split, pieces, hinge, cut = fuller_plate(vertices,faces,net,hinges,args.out)
    extension_plate(args.out)
    print(f'Girih: 25 whole tiles and 18 halves. Penrose window: {counts["thick"]} thick and {counts["thin"]} thin.')
    print(f'Icosahedron: {pieces} fragments, {matched} matching hinges, {split} mismatched cuts. Rulers: {hinge} and {cut}.')


if __name__ == '__main__':
    main()
