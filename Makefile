##
## EPITECH PROJECT, 2026
## raytracer
## Makefile
##

NAME = raytracer

CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++20 -Iinclude -Isrc -I/opt/homebrew/include
LDFLAGS  = -L/opt/homebrew/lib -lconfig++

SRC = 	src/main.cpp 					   \
		src/Math/Vector3D.cpp 			   \
		src/Math/Point3D.cpp 			   \
		src/Math/Color.cpp 				   \
		src/Math/Random.cpp                \
		src/Math/Matrix3x3.cpp	\
		src/RayTracer/Ray.cpp 			   \
		src/RayTracer/Primitives/Sphere.cpp      \
		src/RayTracer/Primitives/Plane.cpp       \
		src/RayTracer/Primitives/Cylinder.cpp      \
		src/RayTracer/Primitives/Cone.cpp       \
		src/RayTracer/Primitives/Triangle.cpp       \
		src/Transformation/Translation.cpp       \
		src/Transformation/Rotation.cpp	\
		src/Math/Rectangle3D.cpp           \
		src/RayTracer/Camera.cpp 		   \
		src/RayTracer/Lights/AmbientLight.cpp     \
		src/RayTracer/Lights/DirectionalLight.cpp \
		src/RayTracer/Materials/IMaterial.cpp        \
		src/RayTracer/AABB.cpp             \
		src/RayTracer/BVH.cpp              \
		src/RayTracer/Renderer.cpp         \
		src/RayTracer/Materials/FlatMaterial.cpp \
		src/RayTracer/Materials/MetalMaterial.cpp \
		src/Parser/SceneParser.cpp         \
		src/Parser/ObjLoader.cpp           \
		src/Factory/Materials/FlatMaterialFactory.cpp      \
		src/Factory/Materials/MetalMaterialFactory.cpp     \
		src/Factory/Materials/CheckerMaterialFactory.cpp   \
		src/Factory/Materials/GlossyMaterialFactory.cpp    \
		src/Factory/Materials/GlassMaterialFactory.cpp     \
		src/Factory/Materials/PerlinMaterialFactory.cpp    \
		src/RayTracer/Materials/CheckerMaterial.cpp        \
		src/RayTracer/Materials/GlossyMaterial.cpp         \
		src/RayTracer/Materials/GlassMaterial.cpp          \
		src/RayTracer/Materials/PerlinMaterial.cpp         \
		src/Factory/Primitives/SphereFactory.cpp       \
		src/Factory/Primitives/PlaneFactory.cpp        \
		src/Factory/Primitives/CylinderFactory.cpp       \
		src/Factory/Primitives/ConeFactory.cpp        \
		src/Factory/Primitives/TriangleFactory.cpp        \
		src/Factory/Lights/DirectionalLightFactory.cpp \


OBJ = $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	@$(CXX) $(OBJ) -o $(NAME) $(LDFLAGS)
	@#run a make clean after to remove the .o files
	@$(MAKE) clean

%.o: %.cpp
	@$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJ)

fclean: clean
	@rm -f $(NAME)

re: fclean all