"""Build a bilingual expression gallery from the native renderer, not mock-up artwork."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
import numpy as np

ROOT = Path(__file__).resolve().parents[1]
W = H = 288
labels = [
    ("平静", "Calm"), ("专注", "Focused"), ("惊讶", "Surprised"), ("兴奋", "Excited"),
    ("开心", "Happy"), ("大笑", "Laughing"), ("生气", "Annoyed"), ("难过", "Sad"),
    ("害怕", "Scared"), ("怀疑", "Suspicious"), ("困惑", "Confused"), ("好奇", "Curious"),
    ("得意", "Proud"), ("羞怯", "Shy"), ("无聊", "Bored"), ("困倦", "Sleepy"),
]
raw = np.frombuffer(Path("expression-preview.raw").read_bytes(), dtype=np.uint8)
assert raw.size == len(labels) * W * H * 4
raw = raw.reshape(len(labels), H, W, 4)
assert len({frame.tobytes() for frame in raw}) == len(labels)
font_dir = Path("/usr/share/fonts/opentype/noto")
regular = font_dir / "NotoSansCJK-Regular.ttc"
bold = font_dir / "NotoSansCJK-Bold.ttc"
title = ImageFont.truetype(str(bold), 32)
label = ImageFont.truetype(str(bold), 25)
sub = ImageFont.truetype(str(regular), 19)

width, height = 1024, 956
canvas = Image.new("RGB", (width, height), "#e8eff5")
draw = ImageDraw.Draw(canvas)
draw.text((width // 2, 22), "16 种表情  ·  16 Expressions", fill="#24374b", font=title, anchor="mt")
for i, (cn, en) in enumerate(labels):
    x = 20 + (i % 4) * 249
    y = 78 + (i // 4) * 217
    draw.rounded_rectangle((x, y, x + 237, y + 205), radius=20, fill="#ffffff")
    a = raw[i]
    alpha = a[:, :, 3:4].astype(np.float32)
    rgb = (a[:, :, [2, 1, 0]].astype(np.float32) * 255 / np.maximum(alpha, 1)).clip(0, 255).astype(np.uint8)
    pet = Image.fromarray(np.concatenate([rgb, alpha.astype(np.uint8)], axis=2), "RGBA")
    # All expressions use identical shape, scale, color, and centered gaze.
    pet = pet.resize((176, 176), Image.Resampling.LANCZOS)
    canvas.paste(pet, (x + (237 - 176)//2, y - 8), pet)
    draw.text((x + 118, y + 151), cn, font=label, fill="#24374b", anchor="mt")
    draw.text((x + 118, y + 179), en, font=sub, fill="#657b90", anchor="mt")
canvas.save(ROOT / "docs/expression-preview.png", optimize=True)
