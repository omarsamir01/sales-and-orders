CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -MMD -MP
INCDIR   = include
SRCDIR   = src
OBJDIR   = obj
BINDIR   = bin

TARGET   = $(BINDIR)/erp_system

SOURCES  = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS  = $(patsubst $(SRCDIR)/%.cpp, $(OBJDIR)/%.o, $(SOURCES))
DEPS     = $(OBJECTS:.o=.d)

.PHONY: all clean distclean run dirs

all: dirs $(TARGET)

dirs:
	@powershell -NoProfile -Command "New-Item -ItemType Directory -Force '$(OBJDIR)','$(BINDIR)','data','exports' | Out-Null"

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Build successful -> $(TARGET)"

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -I$(INCDIR) -c $< -o $@

run: all
	./$(TARGET)

clean:
	@powershell -NoProfile -Command "Remove-Item -Recurse -Force '$(OBJDIR)','$(BINDIR)' -ErrorAction SilentlyContinue; exit 0"
	@echo "Cleaned (build artifacts)."

# Removes demo persistence and report exports under data/ and exports/ (keeps .gitkeep).
distclean: clean
	@powershell -NoProfile -Command "Get-ChildItem -Path 'data','exports' -File -Exclude '.gitkeep' -ErrorAction SilentlyContinue | Remove-Item -Force -ErrorAction SilentlyContinue; exit 0"
	@echo "Distcleaned (data + exports files)."

-include $(DEPS)
