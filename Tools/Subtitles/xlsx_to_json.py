"""Turn the voice transcription spreadsheet into Config/VoiceSubtitles.json.

    python Tools/Subtitles/xlsx_to_json.py <spreadsheet.xlsx> [output.json]

Reads the 'Falas' sheet: the file name is in the 'Arquivo' column and the text in the 'Legenda'
column. The file name is the key, so rows can be sorted or filtered freely. A row with no text is
left out, which means no subtitle for that clip. Needs openpyxl.
"""
import json
import sys
from pathlib import Path

from openpyxl import load_workbook

DEFAULT_OUTPUT = Path(__file__).resolve().parents[2] / "SimCopterRemake/Config/VoiceSubtitles.json"


def read_lines(path):
    rows = load_workbook(path, data_only=True)["Falas"].iter_rows(values_only=True)
    file_column = text_column = None
    lines = {}
    for row in rows:
        if file_column is None:
            if "Arquivo" in row and "Legenda" in row:
                file_column, text_column = row.index("Arquivo"), row.index("Legenda")
            continue
        name = str(row[file_column] or "").strip().lower().removesuffix(".wav")
        text = " ".join(str(row[text_column] or "").split())
        if not name:
            continue
        if name in lines:
            raise SystemExit(f"{name} appears twice")
        lines[name] = text
    if file_column is None:
        raise SystemExit("no header row with 'Arquivo' and 'Legenda'")
    return {name: text for name, text in sorted(lines.items()) if text}


def main():
    if len(sys.argv) not in (2, 3):
        raise SystemExit(__doc__)
    output = Path(sys.argv[2]) if len(sys.argv) == 3 else DEFAULT_OUTPUT
    lines = read_lines(sys.argv[1])
    output.write_text(
        json.dumps({"lines": lines}, indent=2, ensure_ascii=False) + "\n", encoding="utf-8", newline="\n")
    print(f"{len(lines)} subtitles -> {output}")


if __name__ == "__main__":
    main()
