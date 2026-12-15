TARGET=spge
SRCS_C=src/glad.c
SRCS_CPP=src/opengl.cpp src/io.cpp src/utils.cpp src/graph.cpp \
		 src/geometry.cpp src/mesh.cpp src/shader.cpp src/texture.cpp src/material.cpp src/object.cpp src/animation.cpp src/transform.cpp \
		 src/instance.cpp src/particle.cpp src/camera.cpp src/ray.cpp src/renderer.cpp src/debug_draw.cpp src/time.cpp src/scene.cpp src/ressources.cpp \
		 src/gui.cpp src/demo.cpp src/main.cpp
OBJS_C=$(patsubst src/%.c,obj/%.o,$(SRCS_C))
OBJS_CPP=$(patsubst src/%.cpp,obj/%.o,$(SRCS_CPP))
LIB_CPP=lib/imgui.cpp lib/imgui_demo.cpp lib/imgui_draw.cpp lib/imgui_impl_opengl3.cpp lib/imgui_tables.cpp lib/imgui_widgets.cpp lib/imgui_impl_glfw.cpp lib/imgui_stdlib.cpp
OBJS_LIB_CPP=$(patsubst lib/%.cpp,obj/%.o,$(LIB_CPP))
OBJS=$(OBJS_C) $(OBJS_CPP) $(OBJS_LIB_CPP)
LINK=-lGL -lglfw -lglm
INCLUDE=include

$(TARGET): build $(OBJS)
	g++ $(OBJS) -o ./bin/$(TARGET)  $(LINK)

$(OBJS_CPP): obj/%.o: src/%.cpp
	g++ -c $< -o $@ $(FLAGS) -I$(INCLUDE)

$(OBJS_C): obj/%.o: src/%.c
	g++ -c $< -o $@ $(FLAGS) -I$(INCLUDE)

$(OBJS_LIB_CPP): obj/%.o: lib/%.cpp
	g++ -c $< -o $@ $(FLAGS) -Ilib

debug: build
	g++ $(SRCS_C) $(SRCS_CPP) $(LIB_CPP) -o ./bin/debug -g -I$(INCLUDE) $(LINK)

build:
	mkdir -p obj
	mkdir -p bin

clean:
	rm -vf ./bin/*

fclean: clean
	rm -vf ./obj/*.o

re: fclean $(TARGET)
