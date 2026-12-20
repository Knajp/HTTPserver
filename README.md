# HTTP server
A http server, listening on port 8080, made for personal and educational purposes.

## Usage
### To build:
`mkdir build`\
`clang++ src/main.cpp -o build/server` (adjust to your preferred compiler)
### To run:
`build/server` (assuming you used the build method above)
### To add sites:
#### Index:
Modify index.php and style.css in directory root.
#### Subsites:
`mkdir subsites`\
Create PHP or HTML files inside ./subsites, accessible via `localhost:8080/[filename]`
