#include "izzi-svg.h"
#include "izzi-json-basics.h"
#include "izzi-svg-visualization.h"
#include "izzi-svg-graphs-bar.h"

#include <iostream>

/// Render an izzi.visualization/1 JSON document to SVG (or HTML for
/// tables) using the visualization facade.
///
/// Usage: visualization-render [--emit-json] <document.json>
int
main(int argc, char* argv[])
{
  using namespace std;
  using namespace izzi;

  const bool emit_json = argc == 3 && string_view(argv[1]) == "--emit-json";
  if (argc != 2 && !emit_json)
    {
      cerr << "usage: visualization-render [--emit-json] <document.json>" << endl;
      return 1;
    }

  rj::Document json;
  ifstream stream(argv[argc - 1]);
  if (!stream)
    {
      cerr << "visualization-render: cannot open " << argv[argc - 1] << endl;
      return 1;
    }
  string body((istreambuf_iterator<char>(stream)),
	      istreambuf_iterator<char>());
  if (json.Parse<rj::kParseFullPrecisionFlag>(body.c_str(), body.size()).HasParseError()
      || !json.IsObject())
    {
      cerr << "visualization-render: expected a JSON object" << endl;
      return 1;
    }

  const auto doc = visualization_from_json(json);
  if (emit_json)
    {
      cout << emit_visualization_json(doc);
      return 0;
    }
  const string stem = doc.stem.empty() ? "visualization" : doc.stem;

  if (doc.kind == visualization_kind::table)
    {
      ofstream out(stem + ".html");
      out << emit_table_html(doc);
    }
  else
    {
      svg_element rendered = doc.kind == visualization_kind::grid
	? emit_grid(doc, stem)
	: doc.kind == visualization_kind::bar_graph
	? emit_bar_graph(doc, stem)
	: doc.kind == visualization_kind::bar_histogram
	? emit_bar_histogram(doc, stem)
	: doc.kind == visualization_kind::kusama_graph
	? emit_kusama_graph(doc, stem)
	: doc.kind == visualization_kind::chord_graph
	? emit_chord_graph(doc, stem)
	: emit_line_graph(doc, stem);
      (void)rendered;
    }
  cout << "rendered " << stem << endl;
  return 0;
}
