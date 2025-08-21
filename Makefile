# Detect Homebrew LLVM on Linux automatically
HOMEBREW_LLVM := $(shell command -v brew >/dev/null 2>&1 && brew --prefix llvm || echo "")

ifeq ($(HOMEBREW_LLVM),)
# No Homebrew LLVM detected, use system Clang++
CXX := clang++
CXXFLAGS := -std=c++20 -I./include -stdlib=libc++
LDFLAGS := -L./lib -lfmt
else
# Homebrew LLVM detected, use its Clang++ paths
CXX := $(HOMEBREW_LLVM)/bin/clang++
CXXFLAGS := -std=c++20 -I$(HOMEBREW_LLVM)/include -stdlib=libc++
LDFLAGS := -L$(HOMEBREW_LLVM)/lib -Wl,-rpath,$(HOMEBREW_LLVM)/lib -lfmt
endif

# Target and source
TARGET := app
SRC := main.cpp

# Build rule
$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) $(LDFLAGS) -o $(TARGET)

# Clean rule
clean:
	rm -f $(TARGET)

# Note: USE "?=" for using system's CXX compiler, use ":=" for forcing CXX to use the specific compiler.

