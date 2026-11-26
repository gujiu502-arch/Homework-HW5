from __future__ import annotations

import re
import subprocess
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parent
EXERCISES = ["P05", "P06", "P10", "P13", "P15", "P19", "P25", "6.19", "6.33", "6.36", "6.37"]
IMAGE_DIR = ROOT / "images"
IMAGE_DIR.mkdir(exist_ok=True)

FONT_PATH = Path(r"C:\Windows\Fonts\consola.ttf")
FONT = ImageFont.truetype(str(FONT_PATH), 15)
TITLE_FONT = ImageFont.truetype(str(FONT_PATH), 22)


def run(command: list[str], *, input_text: str | None = None, cwd: Path = ROOT) -> str:
    result = subprocess.run(command, input=input_text, text=True, encoding="mbcs", errors="replace", capture_output=True, cwd=cwd)
    if result.returncode:
        raise RuntimeError(f"Command failed: {command}\n{result.stderr}")
    return result.stdout


def render_image(title: str, source: str, output: str) -> None:
    width = 1900
    gap = 36
    panel_width = (width - 3 * gap) // 2
    src_lines = source.rstrip().splitlines()
    out_lines = output.rstrip().splitlines() or ["(no output)"]
    line_height = 19
    height = max(260, 95 + line_height * max(len(src_lines), len(out_lines)))
    canvas = Image.new("RGB", (width, height), "#111827")
    draw = ImageDraw.Draw(canvas)
    draw.text((gap, 22), title + " | Source", font=TITLE_FONT, fill="#93c5fd")
    draw.text((2 * gap + panel_width, 22), title + " | Run output", font=TITLE_FONT, fill="#86efac")
    y0 = 64
    for panel_x, lines in ((gap, src_lines), (2 * gap + panel_width, out_lines)):
        draw.rounded_rectangle((panel_x - 10, y0 - 8, panel_x + panel_width, height - 18), radius=10, fill="#0b1220", outline="#334155", width=2)
        y = y0
        for line in lines:
            draw.text((panel_x, y), line[:108], font=FONT, fill="#e5e7eb")
            y += line_height
    canvas.save(IMAGE_DIR / f"{title}.png")


captured: dict[str, str] = {}
for name in EXERCISES:
    exercise_dir = ROOT / name
    source_name = f"{name}.c"
    if name == "P13":
        source_name = "P13.cpp"
        command = ["g++", "-std=c++17", "-Wall", "-Wextra", "-Wpedantic", source_name, "-o", "P13.exe"]
    else:
        command = ["gcc", "-std=c17", "-Wall", "-Wextra", "-Wpedantic", source_name, "-o", f"{name}.exe"]
    exe_command = [str(exercise_dir / f"{name}.exe")]
    build = subprocess.run(command, text=True, encoding="mbcs", errors="replace", capture_output=True, cwd=exercise_dir)
    if build.returncode:
        raise RuntimeError(f"Build failed for {name}:\n{build.stderr}")

    if name == "6.33":
        output = run(exe_command, input_text="12\n", cwd=exercise_dir) + "\n-- Missing key check --\n" + run(exe_command, input_text="11\n", cwd=exercise_dir)
    else:
        output = run(exe_command, cwd=exercise_dir)
    captured[name] = output

    if name == "P05":
        assert "The value of a is 7" in output and "The value of *aPtr is 7" in output
        addresses = [line.rsplit(" ", 1)[-1] for line in output.splitlines() if line.startswith(("The address", "The value of aPtr", "&*aPtr", "*&aPtr"))]
        assert len(addresses) == 4 and len(set(addresses)) == 1
    elif name in ("P06", "P10", "P13"):
        assert "original value of number is 5" in output and "new value of number is 125" in output
    elif name == "P15":
        assert "2   4   6   8  10  12  37  45  68  89" in output
    elif name == "P19":
        assert output.count("= ") == 16 and all(f"= {n}" in output for n in (10, 20, 30, 40))
    elif name == "P25":
        cards = re.findall(r"^\s*(\d+)\. (.+)$", output, re.M)
        assert len(cards) == 52
        assert [int(n) for n, _ in cards] == list(range(1, 53))
        assert len({card for _, card in cards}) == 52
    elif name == "6.19":
        frequencies = [int(n) for n in re.findall(r"^\s*\d+\s+(\d+)\s+", output, re.M)]
        assert len(frequencies) == 11 and sum(frequencies) == 36000
        assert all(count > 0 for count in frequencies)
    elif name == "6.33":
        assert "12 found at index 5." in output and "11 was not found." in output
    elif name == "6.36":
        assert "esrever gnirts evisruceR" in output
    elif name == "6.37":
        assert "Maximum value: 83" in output

    print(f"PASS {name}: compiled and output checked")
    render_image(name, (exercise_dir / source_name).read_text(encoding="utf-8"), output)

print(f"PASS all {len(EXERCISES)} exercises; screenshots saved under {IMAGE_DIR}")
