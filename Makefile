TARGET   = spge
CXX      = g++
FLAGS    = -std=c++20
INCLUDE  = -Iinclude -Ilib
LINK     = -lGL -lglfw
SRCS_C   = $(shell find src -name '*.c')
SRCS_CPP = $(shell find src -name '*.cpp')
TEST_CPP = $(shell find test -name '*.cpp')

LIB_CPP  = $(wildcard lib/*.cpp lib/*/*.cpp)

OBJS = $(patsubst src/%.c,obj/%.o,$(SRCS_C)) \
       $(patsubst src/%.cpp,obj/%.o,$(SRCS_CPP)) \
       $(patsubst lib/%.cpp,obj/lib/%.o,$(LIB_CPP))

OBJS_TEST = $(patsubst test/%.cpp,obj/test/%.o,$(TEST_CPP))
OBJS_NO_MAIN = $(filter-out obj/main.o,$(OBJS))
DEPS = $(OBJS:.o=.d) $(OBJS_TEST:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS) | bin
	$(CXX) $(OBJS) -o ./bin/$(TARGET) $(LINK)

obj/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) -c $< -o $@ $(FLAGS) $(INCLUDE) -MMD -MP

obj/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CXX) -c $< -o $@ $(FLAGS) $(INCLUDE) -MMD -MP

obj/lib/%.o: lib/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) -c $< -o $@ $(FLAGS) $(INCLUDE) -MMD -MP

obj/test/%.o: test/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) -c $< -o $@ $(FLAGS) $(INCLUDE) -MMD -MP

debug: | bin
	$(CXX) $(SRCS_C) $(SRCS_CPP) $(LIB_CPP) -o ./bin/debug -g $(FLAGS) $(INCLUDE) $(LINK)

bin:
	mkdir -p bin

clean:
	rm -vf ./bin/*

fclean: clean
	rm -rf ./obj

re: fclean
	$(MAKE) $(TARGET)

test: $(OBJS_NO_MAIN) $(OBJS_TEST) | bin
	$(CXX) $(OBJS_NO_MAIN) $(OBJS_TEST) -o ./bin/test $(LINK)
	./bin/test

-include $(DEPS)

.PHONY: all debug clean fclean re test
