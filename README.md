# LSB_IMAGE_STEGNOGRAPHY
A simple C-based project that hides and retrieves secret messages inside images using the Least Significant Bit (LSB) technique. The program allows users to encode text into an image and decode the hidden message back, with no visible change to the image. It uses bitwise operations and file handling to achieve efficient and secure data hiding.

🚀 Features

Encode text into a .bmp image
Decode and extract hidden text
Minimal or no visible distortion to the image
Uses bitwise operations and file handling in C
Simple, modular code structure

📂 Project Structure

├── beautiful.bmp       # Sample image used for encoding
├── secret.txt          # Text to be hidden
├── encode.c            # Encoding logic
├── encode.h
├── decode.c            # Decoding logic
├── decode.h
├── common.h            # Common definitions
├── types.h             # Custom data types
├── test_encode.c       # Main file to test implementation
├── README.md
├── LICENSE
└── .gitignore

🧠 How It Works
In encoding, the program reads the image and replaces the LSB of pixel values with bits of the secret message.
In decoding, it reads those LSBs and reconstructs the original hidden text.

🛠️ Compilation & Usage

Compile
gcc *.c

Run Encoding
./stego -e beautiful.bmp secret.txt output.bmp

Run Decoding
./stego -d output.bmp

📘 Concepts Used

Bitwise operations
File handling
BMP image structure
Modular programming in C

