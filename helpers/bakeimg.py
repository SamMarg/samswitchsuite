from PIL import Image
import struct

def bake_png_to_raw(png_path, output_bin_path):
    # Open the image and force it to RGBA mode
    img = Image.open(png_path).convert('RGBA')
    width, height = img.size
    
    print(f"Processing {png_path} ({width}x{height})...")
    
    with open(output_bin_path, 'wb') as f:
        # Loop through every single pixel row by row
        for y in range(height):
            for x in range(width):
                r, g, b, a = img.getpixel((x, y))
                # Pack pixels cleanly as 32-bit RGBA values (4 bytes)
                f.write(struct.pack('BBBB', r, g, b, a))
                
    print(f"Successfully baked raw data to: {output_bin_path}")
    print(f"Expected metadata: Width = {width}, Height = {height}")

# Run the baker
bake_png_to_raw('../romfs/img.png', 'bg_pixels.bin')