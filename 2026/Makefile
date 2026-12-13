# Share project flags with clangd; CPPFLAGS and CXXFLAGS can add local options.
COMPILE_FLAGS := $(shell cat compile_flags.txt)

SOURCES := $(wildcard day*/day*.cpp)
COMMON_SOURCES := $(wildcard common/*.cpp)
COMMON_OBJECTS := $(COMMON_SOURCES:.cpp=.o)
OBJECTS := $(SOURCES:.cpp=.o) $(COMMON_OBJECTS)
TARGETS := $(SOURCES:.cpp=)
DEPS := $(OBJECTS:.o=.d)

.PHONY: all clean
all: $(TARGETS)

$(TARGETS): %: %.o $(COMMON_OBJECTS)
	$(CXX) $(COMPILE_FLAGS) $(CXXFLAGS) $(LDFLAGS) $(filter %.o,$^) $(LDLIBS) -o $@

%.o: %.cpp compile_flags.txt
	$(CXX) $(COMPILE_FLAGS) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -MF $(@:.o=.d) -MT $@ -c $< -o $@

# Keep object files so subsequent builds can reuse them.
.SECONDARY: $(OBJECTS)

clean:
	rm -f $(TARGETS) $(OBJECTS) $(DEPS)

-include $(DEPS)
