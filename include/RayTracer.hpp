/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** RayTracer
*/

#pragma once
#include "../src/RayTracer/IPrimitive.hpp"
#include "../src/RayTracer/ILight.hpp"
#include "../src/RayTracer/IMaterial.hpp"
#include "../src/RayTracer/Materials/FlatMaterial.hpp"
#include "../src/RayTracer/Materials/MetalMaterial.hpp"
#include "../src/RayTracer/Materials/CheckerMaterial.hpp"
#include "../src/RayTracer/Materials/GlossyMaterial.hpp"
#include "../src/RayTracer/Materials/GlassMaterial.hpp"
#include "../src/RayTracer/Ray.hpp"
#include "../src/RayTracer/Primitives/Sphere.hpp"
#include "../src/RayTracer/Primitives/Plane.hpp"
#include "../src/RayTracer/Primitives/Cylinder.hpp"
#include "../src/RayTracer/Primitives/Cone.hpp"
#include "../src/RayTracer/Primitives/Triangle.hpp"
#include "../src/Transformation/Translation.hpp"
#include "../src/RayTracer/Camera.hpp"
#include "../src/RayTracer/Lights/AmbientLight.hpp"
#include "../src/RayTracer/Lights/DirectionalLight.hpp"
#include "../src/RayTracer/Scene.hpp"
#include "../src/RayTracer/Renderer.hpp"
#include "../src/Factory/IMaterialFactory.hpp"
#include "../src/Factory/IPrimitiveFactory.hpp"
#include "../src/Factory/ILightFactory.hpp"
#include "../src/Transformation/Rotation.hpp"
