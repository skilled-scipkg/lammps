# lammps source map: Utils

Generated from source roots:
- `src`
- `doc/utils`

Use this map only after exhausting the topic docs in `doc_map.md`.

## Topic query tokens
- `arg`
- `config`
- `converter`
- `file`
- `format`
- `parse`
- `reader`
- `requirements`
- `sphinx`
- `table`
- `token`
- `tools`
- `utils`

## Fast source navigation
- `rg -n "<symbol_or_keyword>" src doc/utils`
- `rg -n "class|def|struct|namespace" src doc/utils`
- If parser behavior is unclear, inspect reader/tokenizer implementation before higher-level command code.

## Suggested source entry points
- `src/utils.h` | score: 22 | matched tokens: tools, utils
- `src/utils.cpp` | score: 22 | matched tokens: tools, utils
- `src/tokenizer.h` | score: 22 | matched tokens: parse, token, utils
- `src/tokenizer.cpp` | score: 22 | matched tokens: parse, token, utils
- `src/text_file_reader.h` | score: 22 | matched tokens: file, parse, reader
- `src/text_file_reader.cpp` | score: 22 | matched tokens: file, parse, reader
- `src/table_file_reader.h` | score: 22 | matched tokens: file, reader, table
- `src/table_file_reader.cpp` | score: 22 | matched tokens: file, reader, table
- `src/potential_file_reader.h` | score: 20 | matched tokens: file, parse, reader
- `src/potential_file_reader.cpp` | score: 20 | matched tokens: file, parse, reader
- `src/platform.h` | score: 18 | matched tokens: config, tools, utils
- `src/platform.cpp` | score: 18 | matched tokens: config, tools, utils
- `src/arg_info.h` | score: 18 | matched tokens: arg, parse, utils
- `src/arg_info.cpp` | score: 18 | matched tokens: arg, parse, utils
- `doc/utils/converters/lammpsdoc/txt2rst.py` | score: 16 | matched tokens: converter, sphinx, tools
- `doc/utils/converters/lammpsdoc/doc_anchor_check.py` | score: 16 | matched tokens: converter, sphinx, tools
