# Simple Makefile for Raylium (fallback kalo ga pake CMake)

CXX = g++
NVCC = nvcc
CXXFLAGS = -std=c++17 -O3 -fopenmp -march=native -I./include -DUSE_CUDA
LDFLAGS = -fopenmp -L/usr/local/cuda/lib64 -lcudart
NVFLAGS = -arch=sm_61 -I./include -DUSE_CUDA

SRCDIR = src
BUILDDIR = build
BINDIR = bin

CPP_SOURCES = $(wildcard $(SRCDIR)/*.cpp) $(wildcard $(SRCDIR)/cpu/*.cpp)
CU_SOURCES = $(wildcard $(SRCDIR)/gpu/*.cu)
CPP_OBJECTS = $(patsubst $(SRCDIR)/%.cpp,$(BUILDDIR)/%.o,$(CPP_SOURCES))
CU_OBJECTS = $(patsubst $(SRCDIR)/%.cu,$(BUILDDIR)/%.o,$(CU_SOURCES))
TARGET = $(BINDIR)/raylium

.PHONY: all clean run

all: $(TARGET)

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(BUILDDIR)/%.o: $(SRCDIR)/%.cu | $(BUILDDIR)
	$(NVCC) $(NVFLAGS) -c -o $@ $<

$(TARGET): $(CPP_OBJECTS) $(CU_OBJECTS) | $(BINDIR)
	$(CXX) $(LDFLAGS) -o $@ $(CPP_OBJECTS) $(CU_OBJECTS)

$(BUILDDIR):
	mkdir -p $(BUILDDIR)/gpu $(BUILDDIR)/cpu

$(BINDIR):
	mkdir -p $(BINDIR)

clean:
	rm -rf $(BUILDDIR) $(BINDIR)
	rm -f output/*.ppm output/*.png

run: $(TARGET)
	./$(TARGET) --scene cornell_box --samples 50 --width 400 --height 300
