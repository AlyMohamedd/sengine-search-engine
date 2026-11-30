# SEngine: Mini Search Engine in C++

An algorithms lab project: a small console search engine that ranks web pages with PageRank and the number of times each page has been shown to users.

## How it works

1. **Loads three CSV files** (all in `SEngine/`):
   - `KeyWord_File.csv`: keywords for each web page
   - `Web_Graph.csv`: links between pages (`from,to`)
   - `Impressions.csv`: how many times each page has been shown
2. **Computes PageRank** iteratively over the web graph. It starts every page at 1, divides each page's rank among its outgoing links, then normalises the ranks.
3. **Searches** by keyword. The query can be:
   - a quoted phrase: `"data structure"`
   - `word1 AND word2`
   - `word1 OR word2`
   - plain words: `word1 word2`
4. **Updates impressions** in `Impressions.csv` after each search.

The `test1.html` to `test4.html` files are sample pages used by the demo data.

## Build and run

The code uses Windows headers (`conio.h`, `windows.h`), so it targets Visual Studio on Windows.

1. Open `SEngine.sln` in Visual Studio.
2. Build and run. Run it from the folder containing the CSV files, because they are opened by relative path.
3. Choose `1` for a new search and type your query.

## Files

- `SEngine/source.cpp`: all of the logic (loading, PageRank, query parsing, matching, ranking)
- `SEngine/*.csv`: sample data
- `SEngine.sln`, `SEngine.vcxproj`: Visual Studio project files
