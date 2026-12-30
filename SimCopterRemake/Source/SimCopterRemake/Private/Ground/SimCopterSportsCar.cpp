// Copyright Epic Games, Inc. All Rights Reserved.

#include "Ground/SimCopterSportsCar.h"

#include "Formats/MaxisMeshReader.h"

const TCHAR* const FSimCopterSportsCar::TableName = TEXT("SPORTSCAR");

namespace
{
// The palette entries the original cars use for the same parts.
constexpr uint8 Body = FSimCopterSportsCar::BodyRamp * 0x10;
constexpr uint8 Dark = 0x30;  // underside, wheel arches, lower bumpers
constexpr uint8 Black = 0x00; // windows, tyres
constexpr uint8 Lamp = 0x10;  // tail lamps, as on AUTO3

struct FSportsCarPoint
{
	float X;
	float Y;
	float Z;
};

struct FSportsCarFace
{
	uint8 Material;
	TArray<uint16> Indices;
};

// One side of the car, in the original's model units (1.0 is 0x10000). Point N becomes vertex
// 2N at -X and vertex 2N+1 at +X.
const FSportsCarPoint HalfPoints[] = {
	{3.0500f, 3.0000f, 10.1000f},
	{3.1000f, 2.3000f, 10.7000f},
	{3.1000f, 1.3500f, 10.3000f},
	{3.8000f, 4.3000f, 2.9000f},
	{4.0000f, 4.7500f, -4.6000f},
	{3.9000f, 4.9500f, -8.0000f},
	{3.7500f, 4.9500f, -10.2000f},
	{3.7500f, 2.7000f, -10.4000f},
	{3.7500f, 1.5000f, -10.0000f},
	{3.3000f, 1.3500f, 8.4000f},
	{3.3600f, 2.9000f, 7.7000f},
	{3.5600f, 2.9000f, 5.5000f},
	{3.6200f, 1.3500f, 4.8000f},
	{4.0000f, 1.3500f, -4.7000f},
	{4.0000f, 3.0500f, -5.5000f},
	{3.9500f, 3.0500f, -7.7000f},
	{3.9000f, 1.3500f, -8.5000f},
	{2.9000f, 6.2500f, -0.7000f},
	{2.9000f, 6.2500f, -3.7000f},
	{3.4500f, 4.4500f, -10.3400f},
	{1.2000f, 4.4500f, -10.3400f},
	{1.2000f, 3.6000f, -10.4200f},
	{3.4500f, 3.6000f, -10.4200f},
	{3.7000f, 6.0500f, -9.0000f},
	{3.7000f, 6.2500f, -10.7000f},
	{3.7000f, 5.8000f, -9.0000f},
	{3.7000f, 6.0000f, -10.7000f},
	{3.7000f, 4.9500f, -9.2000f},
	{3.7000f, 4.9500f, -10.1000f},
	{3.7000f, 2.0440f, 7.9858f},
	{3.7000f, 2.8558f, 7.1740f},
	{3.7000f, 2.8558f, 6.0260f},
	{3.7000f, 2.0440f, 5.2142f},
	{3.7000f, 0.8960f, 5.2142f},
	{3.7000f, 0.0842f, 6.0260f},
	{3.7000f, 0.0842f, 7.1740f},
	{3.7000f, 0.8960f, 7.9858f},
	{4.0700f, 2.0440f, -5.2142f},
	{4.0700f, 2.8558f, -6.0260f},
	{4.0700f, 2.8558f, -7.1740f},
	{4.0700f, 2.0440f, -7.9858f},
	{4.0700f, 0.8960f, -7.9858f},
	{4.0700f, 0.0842f, -7.1740f},
	{4.0700f, 0.0842f, -6.0260f},
	{4.0700f, 0.8960f, -5.2142f},
};

const FSportsCarFace CarFaces[] = {
	{Body, {4, 2, 0, 20, 18}},
	{Body, {19, 21, 1, 3, 5}},
	{Body, {0, 6, 22, 20}},
	{Body, {21, 23, 7, 1}},
	{Body, {6, 24, 22}},
	{Body, {23, 25, 7}},
	{Body, {6, 8, 26, 24}},
	{Body, {25, 27, 9, 7}},
	{Body, {8, 28, 26}},
	{Body, {27, 29, 9}},
	{Body, {8, 10, 30, 28}},
	{Body, {29, 31, 11, 9}},
	{Body, {10, 12, 14, 32, 30}},
	{Body, {31, 33, 15, 13, 11}},
	{Body, {14, 16, 32}},
	{Body, {33, 17, 15}},
	{Body, {0, 1, 7, 6}},
	{Body, {2, 3, 1, 0}},
	{Dark, {4, 5, 3, 2}},
	{Body, {34, 35, 37, 36}},
	{Body, {10, 11, 13, 12}},
	{Body, {12, 13, 15, 14}},
	{Dark, {14, 15, 17, 16}},
	{Body, {36, 10, 8}},
	{Body, {9, 11, 37}},
	{Black, {6, 7, 35, 34}},
	{Black, {36, 37, 11, 10}},
	{Black, {6, 34, 36, 8}},
	{Black, {9, 37, 35, 7}},
	{Lamp, {38, 40, 42, 44}},
	{Lamp, {45, 43, 41, 39}},
	{Dark, {18, 20, 22, 24}},
	{Dark, {25, 23, 21, 19}},
	{Dark, {26, 28, 30, 32}},
	{Dark, {33, 31, 29, 27}},
	{Dark, {24, 25, 19, 18}},
	{Dark, {32, 33, 27, 26}},
	{Dark, {18, 19, 5, 4}},
	{Dark, {26, 27, 25, 24}},
	{Dark, {16, 17, 33, 32}},
	{Body, {46, 47, 49, 48}},
	{Body, {52, 53, 51, 50}},
	{Body, {50, 51, 47, 46}},
	{Body, {48, 49, 53, 52}},
	{Body, {46, 48, 52, 56, 54, 50}},
	{Body, {51, 55, 57, 53, 49, 47}},
	{Black, {58, 60, 62, 64, 66, 68, 70, 72}},
	{Black, {73, 71, 69, 67, 65, 63, 61, 59}},
	{Black, {74, 76, 78, 80, 82, 84, 86, 88}},
	{Black, {89, 87, 85, 83, 81, 79, 77, 75}},
};
}

bool FSimCopterSportsCar::IsTableName(const FString& Name)
{
	return Name.Equals(TableName, ESearchCase::IgnoreCase);
}

FMaxisMeshObject FSimCopterSportsCar::BuildMeshObject()
{
	FMaxisMeshObject Object;
	Object.Header.TableName = TableName;
	Object.Header.ObjectName = TableName;
	Object.Header.Id = ObjectId;

	for (const FSportsCarPoint& Point : HalfPoints)
	{
		for (const float Side : {-1.0f, 1.0f})
		{
			FMaxisMeshVertex& Vertex = Object.Vertices.AddDefaulted_GetRef();
			Vertex.X = FMath::RoundToInt32(Point.X * Side * 65536.0f);
			Vertex.Y = FMath::RoundToInt32(Point.Y * 65536.0f);
			Vertex.Z = FMath::RoundToInt32(Point.Z * 65536.0f);
		}
	}

	for (const FSportsCarFace& Source : CarFaces)
	{
		FMaxisMeshFace& Face = Object.Faces.AddDefaulted_GetRef();
		Face.FaceType = 0x0f; // flat palette-coloured polygon
		Face.Flags = 3;       // as on every body face of the original cars
		Face.MaterialIndex = Source.Material;
		Face.VertexIndices = Source.Indices;
		Face.VertexCount = static_cast<uint16>(Source.Indices.Num());
	}

	Object.Header.VertexCount = static_cast<uint16>(Object.Vertices.Num());
	Object.Header.FaceCount = static_cast<uint16>(Object.Faces.Num());
	return Object;
}
