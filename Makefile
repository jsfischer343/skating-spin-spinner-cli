version = 1.1
src_files = ./src/main.cc ./src/spinchecker.cc ./src/spinspinner.cc ./src/spin.cc ./src/spinposition.cc ./src/spinsegment.cc
debug_args = -g -Wall -Wextra -Wpedantic
all: static windows32 windows64
debug:
	g++ $(debug_args) $(src_files) -o spinspinner
static:
	g++ $(src_files) -o spinspinner-linux-x86_64-v$(version).bin -static -s
windows32:
	i686-w64-mingw32-g++ $(src_files) -o spinspinner-w32-v$(version).exe -static -s
windows64:
	x86_64-w64-mingw32-g++ $(src_files) -o spinspinner-w64-v$(version).exe -static -s
clean:
	rm -f ./spinspinner
