"""Six measured photo windows paired with geometric idealizations."""

import base64
import csv
import hashlib
import io
import math
from pathlib import Path

from drawing import (BLUE, CLAY, GOLD, GUIDE, INK, PALE, PAPER, SAND, TEAL, XLINK,
                     add, dot, face, line, plate, rect, save, text, view)
from geometry import require, turn


def rosette(node, center, guide=False):
    petal = [r * turn(a) for r, a in [(.22, 0), (.49, -7), (.91, -8.6), (1, -5),
                                      (1, 5), (.91, 8.6), (.49, 7)]]
    for i in range(16):
        u = turn(i * 22.5)
        if guide:
            line(node, [center, center + 1.08*u], GUIDE, .012)
        face(node, [center + u*z for z in petal], INK if not guide or i == 0 else SAND, PAPER, .012)
    if guide:
        for r in (.22, .49, 1):
            dot(node, center, r, 'none', GUIDE, .012)
    star = [center + (.25 if i % 2 == 0 else .205) * turn(i * 11.25) for i in range(32)]
    face(node, star, TEAL, PAPER, .014)


def cubes(node, center, guide=False):
    corners = [center + turn(-90 + i*60) for i in range(6)]
    for i, color in enumerate((BLUE, INK, SAND)):
        j = 2*i
        face(node, [center, corners[j], corners[(j+1)%6], corners[(j+2)%6]], color, PAPER, .012)
    if guide:
        for j in range(3):
            line(node, [corners[j], corners[j+3]], CLAY, .018)
        dot(node, center, .045, CLAY)


def satellite(node, center):
    for i in range(8):
        u = turn(45*i)
        pentagon = [.28 + .137*turn(72*j) for j in range(5)]
        face(node, [center + u*p for p in pentagon], GOLD, PAPER, .018)
    face(node, [center + (.19 if j%2==0 else .105)*turn(22.5*j) for j in range(16)], INK)


def arcade(node, center, guide=False):
    x, y = center.real, center.imag
    curve = (f'M {x-.55} {y+.38} Q {x-.48} {y+.31} {x-.48} {y+.14} '
             f'C {x-.48} {y-.10} {x-.28} {y-.39} {x} {y-.43} '
             f'C {x+.28} {y-.39} {x+.48} {y-.10} {x+.48} {y+.14} '
             f'Q {x+.48} {y+.31} {x+.55} {y+.38}')
    add(node, 'path', d=curve, fill='none', stroke=INK, stroke_width='.071', stroke_linecap='round')
    add(node, 'path', d=curve, fill='none', stroke=SAND, stroke_width='.037', stroke_linecap='round')
    if guide:
        line(node, [center-.5+.38j, center+.5+.38j], GUIDE, .014)
        line(node, [center-.58j, center+.46j], GUIDE, .014)
        dot(node, center-.43j, .045, CLAY)


def merlon(node, center, guide=False):
    steps = 7
    right = []
    for i in range(steps):
        y = -.5 + i/steps
        w = .052 + .435*i/steps
        right += [complex(w, y), complex(w-.047, y+.094), complex(w+.435/steps, y+1/steps)]
        if guide:
            line(node, [center-.62+y*1j, center+.62+y*1j], GUIDE, .009)
    other = [-z.conjugate() for z in reversed(right)]
    face(node, [center + z for z in [*right, *other]], INK, INK, .01)
    if guide:
        line(node, [center-.55j, center+.55j], CLAY, .016)


def grille(node, cols, rows, guide=False):
    r = .40
    for j in range(rows+1):
        for i in range(cols+1):
            start = complex(i, j)
            side = 1 if (i+j) % 2 == 0 else -1
            directions = ([1] if i < cols else []) + ([1j] if j < rows else [])
            for u in directions:
                middle = start + u/2
                line(node, [start, start+u], SAND, .072)
                arc = [middle + u*r*complex(math.cos(t*math.pi/32), side*math.sin(t*math.pi/32))
                       for t in range(33)]
                line(node, arc, SAND, .078)
            if i < cols and j < rows:
                axis = 1j if side == 1 else 1
                mid = start + (.5+.5j)
                line(node, [mid-axis*(.5-r), mid+axis*(.5-r)], SAND, .073)
                if guide:
                    dot(node, mid, .034, CLAY)
    for j in range(rows+1):
        for i in range(cols+1):
            dot(node, complex(i,j), .074, INK, SAND, .068)


def horseshoe(node, center, guide=False):
    outer, inner = 1, .53
    drop = .18
    inner_center = center + drop*1j
    count = 21
    beta = math.degrees(math.asin((.5-drop)/inner))
    for i in range(count):
        fractions = [(i+k/6)/count for k in range(7)]
        ring = [center+outer*turn(150+240*t) for t in fractions]
        ring += [inner_center+inner*turn(180-beta+(180+2*beta)*t) for t in fractions[::-1]]
        face(node, ring, CLAY if i%2==0 else SAND, PAPER, .006)
    if guide:
        for c, r in ((center, outer), (inner_center, inner)):
            dot(node, c, r, 'none', GUIDE, .012)
            dot(node, c, .032, TEAL)
        line(node, [center-.20, center+.20], TEAL, .012)
        line(node, [inner_center-.20, inner_center+.20], TEAL, .012)


MOTIFS = {
    'rosette': ('Sixteen-petal mosaic', 'Petal and radial divisions', 'Staggered rosettes'),
    'cubes': ('Three-tone lozenges', 'Three faces in one hexagon', 'Cube pavement'),
    'arcade': ('Carved rows of arches', 'Crown, axis and springing', 'Half-pitch offset'),
    'merlons': ('Serrated tile border', 'Seven courses', 'Continuous frieze'),
    'grille': ('Pierced screen', 'Two-by-two repeat', 'Reversed semicircles'),
    'arch': ('Striped horseshoe', 'Centers of the two arcs', 'Alternating voussoirs'),
}


def draw_motif(node, motif, frame, guide):
    if motif == 'grille':
        cols, rows = (2, 2) if guide else (5, 3)
        v = view(node, frame, (-.14, -.14, cols+.14, rows+.14), INK)
        grille(v, cols, rows, guide)
    elif motif == 'arch':
        v = view(node, frame, (-1.15, -1.12, 1.15, 1.12 if guide else .65))
        horseshoe(v, 0j, guide)
    elif guide:
        v = view(node, frame, (-1.23,-1.14,1.23,1.14) if motif in ('rosette','cubes') else (-.85,-.62,.85,.62))
        {'rosette': rosette, 'cubes': cubes, 'arcade': arcade, 'merlons': merlon}[motif](v, 0j, True)
    elif motif == 'merlons':
        v = view(node, frame, (-2.85,-.8,2.85,.8))
        for i in range(-3,4):
            merlon(v, complex(i,0))
        for y in (-.63,.5):
            rect(v, -3, y, 6, .12, TEAL)
    else:
        bounds = (-2.7,-1.60,2.7,1.60) if motif == 'rosette' else (-2.2,-1.24,2.2,1.24)
        v = view(node, frame, bounds, SAND if motif == 'arcade' else PAPER, 'slice')
        for j in range(-3,4):
            for i in range(-3,4):
                if motif == 'rosette':
                    p = complex(2.90*(i+(j%2)/2), 1.45*j)
                    if abs(p.real) < 3.8 and abs(p.imag) < 2.7:
                        rosette(v, p)
                    if abs(p.real+1.45) < 3.2 and abs(p.imag) < 2.1:
                        satellite(v,p+1.45)
                elif motif == 'cubes':
                    cubes(v, complex(math.sqrt(3)*(i+(j%2)/2), 1.5*j))
                else:
                    arcade(v, complex(i+(j%2)/2, j*.48))


def photo_detail(node, row, folder, frame):
    from PIL import Image, ImageOps

    path = folder / row['archive_path']
    require(hashlib.sha256(path.read_bytes()).hexdigest() == row['source_sha256'], f'photo changed: {path.name}')
    with Image.open(path) as original:
        photo = ImageOps.exif_transpose(original)
        cropped = photo.crop(tuple(int(row[k]) for k in ('left', 'top', 'right', 'bottom'))).convert('RGB')
    cropped.thumbnail((630, 414), Image.Resampling.LANCZOS)
    data = io.BytesIO()
    cropped.save(data, 'JPEG', quality=86)
    x, y, width, height = frame
    img = add(node, 'image', x=x, y=y, width=width, height=height, preserveAspectRatio='xMidYMid meet')
    img.set(f'{{{XLINK}}}href', 'data:image/jpeg;base64,' + base64.b64encode(data.getvalue()).decode('ascii'))


def fieldwork(manifest, folder, output):
    with manifest.open(encoding='utf-8') as source:
        rows = list(csv.DictReader(source, delimiter='\t'))
    for city, title in [('marrakech','Marrakech'), ('granada','Granada'), ('cordoba','Córdoba')]:
        chosen = [r for r in rows if r['city'] == city]
        require(len(chosen) == 2, f'two evidence photographs expected for {title}')
        sheet = plate(title + ' architectural details', 'Two photographic details with a construction and an ornament for each.', height=566)
        for i, row in enumerate(chosen):
            y = 16 + i*277
            motif = row['motif']
            detail, construction, field = MOTIFS[motif]
            text(sheet, 20, y+20, detail, size=20, bold=True)
            text(sheet, 380, y+20, construction, size=18)
            text(sheet, 740, y+20, field, size=18)
            photo_detail(sheet, row, folder, (20, y+35, 320, 194))
            text(sheet, 20, y+250, Path(row['archive_path']).name, size=14, color=BLUE)
            draw_motif(sheet, motif, (375, y+42, 300, 185), True)
            draw_motif(sheet, motif, (726, y+35, 331, 194), False)
        line(sheet, [20+280j,1060+280j], GUIDE, .7)
        save(sheet, output/f'{city}.svg')
