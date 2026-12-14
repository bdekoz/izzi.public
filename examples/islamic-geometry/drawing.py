"""Small SVG drawing vocabulary shared by the study plates."""

from pathlib import Path
from xml.etree import ElementTree as ET

PAPER = '#faf6ec'
INK = '#21353a'
TEAL = '#176b68'
PALE = '#b0d1c3'
BLUE = '#4a6484'
CLAY = '#ac5039'
GOLD = '#dbab59'
SAND = '#ebddc3'
GUIDE = '#a79880'
XLINK = 'http://www.w3.org/1999/xlink'
ET.register_namespace('xlink', XLINK)


def fmt(x):
    return f'{x:.5f}'.rstrip('0').rstrip('.') if abs(x) >= .000005 else '0'


def add(node, tag, **attrs):
    return ET.SubElement(node, tag, {k.replace('_', '-'): str(v) for k, v in attrs.items()})


def rect(node, x, y, w, h, fill):
    return add(node, 'rect', x=x, y=y, width=w, height=h, fill=fill)


def text(node, x, y, value, *, size=16, color=INK, bold=False):
    el = add(node, 'text', x=x, y=y, fill=color, font_size=size,
             font_family='DejaVu Sans, sans-serif', font_weight='bold' if bold else 'normal')
    el.text = value


def plate(title, description, width=1080, height=380):
    node = ET.Element('svg', {'xmlns': 'http://www.w3.org/2000/svg', 'viewBox': f'0 0 {width} {height}',
                              'width': str(width), 'height': str(height), 'role': 'img',
                              'aria-labelledby': 'title desc'})
    add(node, 'title', id='title').text = title
    add(node, 'desc', id='desc').text = description
    rect(node, 0, 0, width, height, PAPER)
    return node


def save(node, path):
    ET.indent(node, space='  ')
    Path(path).write_text(ET.tostring(node, encoding='unicode') + '\n', encoding='utf-8')


def view(node, frame, bounds, fill=None, fit='meet'):
    x, y, width, height = frame
    left, top, right, bottom = bounds
    inner = add(node, 'svg', x=x, y=y, width=width, height=height,
                viewBox=' '.join(map(fmt, [left, top, right-left, bottom-top])),
                preserveAspectRatio='xMidYMid ' + fit, overflow='hidden')
    if fill:
        rect(inner, left, top, right-left, bottom-top, fill)
    # The viewport can be wider than the selected model window when letterboxed.
    key = f'window-{x}-{y}'
    clip = add(add(inner, 'defs'), 'clipPath', id=key)
    rect(clip, left, top, right-left, bottom-top, INK)
    return add(inner, 'g', clip_path=f'url(#{key})')


def line(node, points, color=INK, width=.025, fill='none', close=False, **attrs):
    data = 'M' + ' L'.join(f'{fmt(p.real)},{fmt(p.imag)}' for p in points)
    return add(node, 'path', d=data + (' Z' if close else ''), fill=fill, stroke=color,
               stroke_width=fmt(width), stroke_linejoin='round', stroke_linecap='round', **attrs)


def face(node, points, fill, color=PAPER, width=.025, **attrs):
    return line(node, points, color, width, fill, True, **attrs)


def dot(node, p, radius, fill, stroke='none', width=.02):
    return add(node, 'circle', cx=fmt(p.real), cy=fmt(p.imag), r=fmt(radius), fill=fill,
               stroke=stroke, stroke_width=fmt(width))


def padded(points, margin=.06):
    xs = [p.real for p in points]
    ys = [p.imag for p in points]
    d = margin * max(max(xs)-min(xs), max(ys)-min(ys))
    return min(xs)-d, min(ys)-d, max(xs)+d, max(ys)+d
