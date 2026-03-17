import subprocess
from PIL import Image, ImageDraw, ImageFont

binary = "./build/mandelbrot"
min_zoom = 1e-10

zooms = []
z = 1.0
while z >= min_zoom:
    zooms.append(z)
    z /= 10

frames = []
for zoom in zooms:
    zoom_str = f"{zoom:.0e}"
    print(f"rendering zoom={zoom_str}")
    subprocess.run([binary, zoom_str], check=True)
    img = Image.open("mandelbrot.png").copy()
    draw = ImageDraw.Draw(img)
    font = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 48)
    draw.text((20, 20), f"zoom = {zoom_str}", fill="white", font=font)
    frames.append(img)

frames[0].save(
    "zoom_animation.gif",
    save_all=True,
    append_images=frames[1:],
    loop=0,
    duration=500,
)
print("saved zoom_animation.gif")
