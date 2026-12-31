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


# WEB
WEB_DIR    = build-web
WEB_FLAGS  = -std=c++20 -O2
WEB_ASSETS = $(shell find assets/shaders -type f) $(shell find assets/mesh -type f) $(shell find assets/textures -type f)
WEB_LINK   = -O2 -sUSE_GLFW=3 \
             -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 \
             -sINITIAL_MEMORY=256MB -sSTACK_SIZE=1MB \
             --preload-file assets/shaders \
             --preload-file assets/mesh \
			 --preload-file assets/textures

WEB_SRCS_C = $(filter-out %glad.c,$(SRCS_C))

OBJS_WEB = $(patsubst src/%.c,web_obj/%.o,$(WEB_SRCS_C)) \
           $(patsubst src/%.cpp,web_obj/%.o,$(SRCS_CPP)) \
           $(patsubst lib/%.cpp,web_obj/lib/%.o,$(LIB_CPP))

web: $(WEB_DIR)/index.html

$(WEB_DIR)/index.html: $(OBJS_WEB) $(WEB_ASSETS)
	@mkdir -p $(WEB_DIR)
	em++ $(OBJS_WEB) -o $@ $(WEB_LINK)

web_obj/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	em++ -c $< -o $@ $(WEB_FLAGS) $(INCLUDE) -MMD -MP

web_obj/%.o: src/%.c
	@mkdir -p $(dir $@)
	emcc -c $< -o $@ -O2 $(INCLUDE) -MMD -MP

web_obj/lib/%.o: lib/%.cpp
	@mkdir -p $(dir $@)
	em++ -c $< -o $@ $(WEB_FLAGS) $(INCLUDE) -MMD -MP

serve: web
	python3 -m http.server -d $(WEB_DIR)

web-clean:
	rm -rf web_obj $(WEB_DIR)


debug: | bin
	$(CXX) $(SRCS_C) $(SRCS_CPP) $(LIB_CPP) -o ./bin/debug -g $(FLAGS) $(INCLUDE) $(LINK)

bin:
	mkdir -p bin

clean:
	rm -vf ./bin/*

fclean: clean
	rm -rf ./obj
	rm -rf ./web_obj

re: fclean
	$(MAKE) $(TARGET)

test: $(OBJS_NO_MAIN) $(OBJS_TEST) | bin
	$(CXX) $(OBJS_NO_MAIN) $(OBJS_TEST) -o ./bin/test $(LINK)
	./bin/test

-include $(DEPS)
-include $(OBJS_WEB:.o=.d)
.PHONY: web all debug clean fclean re test
