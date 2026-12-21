#pragma once
#include <ucsl/resources/btmesh/v3.h>

namespace hh::physics {
    class ResPhysicsMesh : public fnd::ManagedResource {
    public:
        struct Dimensions {
            enum class ShapeType : unsigned char {
                SPHERE,
                BOX,
                CAPSULE,
                CYLINDER,
                MESH = 7
            };

            struct Sphere {
                float radius;
            };

            struct Box {
                csl::math::Vector3 extents;
            };

            struct Capsule {
                csl::math::Vector3 size;
            };

            struct Cylinder {
                csl::math::Vector3 extents;
            };

            struct Mesh {
                csl::math::Vector3 a;
                csl::math::Vector3 b;
                csl::math::Vector3 c;
            };

            ShapeType shapeType;
            union {
                Sphere sphere;
                Box box;
                Capsule capsule;
                Cylinder cylinder;
                Mesh mesh;
            };
        };

        struct MeshInfo {
            struct Face {
                unsigned int a, b, c;
            };

            csl::ut::MoveArray<csl::math::Vector3> vertices;
            csl::ut::MoveArray<Face> faces;
            csl::fnd::IAllocator* allocator;

            inline MeshInfo(csl::fnd::IAllocator* allocator) : vertices{ allocator }, faces{ allocator }, allocator{ allocator } {}
            ~MeshInfo() {
                vertices.~MoveArray();
                faces.~MoveArray();
            }
        };

        static void UnpackId(unsigned int id, unsigned int& shapeIndex, unsigned int& faceIndex);
        static unsigned int PackId(unsigned int shapeIndex, unsigned int faceIndex);

        virtual bool GetMeshInfo(csl::ut::MoveArray<MeshInfo*>& meshInfos, csl::fnd::IAllocator* allocator) const = 0;
        virtual bool ResolveId(unsigned int id, unsigned int& shapeIndex, unsigned int& faceIndex) const = 0;
        virtual bool CreateId(unsigned int shapeIndex, unsigned int faceIndex, unsigned int& id) const = 0;
        virtual bool GetDimensionsAndWorldPosition(unsigned int id, Dimensions& dimensions, hh::fnd::WorldPosition* childPosition = nullptr) const = 0;
        virtual int GetFaceType(unsigned int id) const = 0;
        virtual int GetFaceType(unsigned int shapeIndex, unsigned int faceIndex) const = 0;
        virtual int GetLayer(unsigned int id) const = 0;
        virtual int GetLayer(unsigned int shapeIndex, unsigned int faceIndex = 0) const = 0;
        virtual bool IsConvex() const = 0;
        virtual bool IsConvex(unsigned int id) const = 0;
        virtual int64_t PM_UnkFunc10(int64_t a2) = 0;
        virtual int64_t PM_UnkFunc11(int64_t a2) = 0;
        virtual int64_t PM_UnkFunc12(int64_t a2) = 0;

        MANAGED_RESOURCE_CLASS_DECLARATION(ResPhysicsMesh);
    };

    class ResPhysicsMeshBullet : public ResPhysicsMesh {
    public:
        csl::ut::InplaceMoveArray<btCollisionShape*, 1> collisionShapes;
        csl::ut::MoveArray<csl::ut::MoveArray<int>> faceMaterials;
        csl::ut::PointerMap<btCollisionShape*, csl::ut::MoveArray<int>*> shapesFaceMaterials;
        csl::ut::MoveArray<int64_t> unk3; // uses BtAllocator
        csl::ut::MoveArray<int64_t> unk4; // uses BtAllocator
        csl::ut::MoveArray<int64_t> unk5;
        csl::ut::MoveArray<int64_t> unk6;

        virtual void Load(void* data, size_t size) override;
        virtual void Unload() override;

        // packedId is first 12 bits index of the child, and the rest is an index idx
        virtual bool GetMeshInfo(csl::ut::MoveArray<MeshInfo*>& meshInfos, csl::fnd::IAllocator* allocator) const override;
        virtual bool ResolveId(unsigned int id, unsigned int& shapeIndex, unsigned int& faceIndex) const override;
        virtual bool CreateId(unsigned int shapeIndex, unsigned int faceIndex, unsigned int& id) const override;
        virtual bool GetDimensionsAndWorldPosition(unsigned int id, Dimensions& dimensions, hh::fnd::WorldPosition* childPosition = nullptr) const override;
        virtual int GetFaceType(unsigned int id) const override;
        virtual int GetFaceType(unsigned int shapeIndex, unsigned int faceIndex) const override;
        virtual int GetLayer(unsigned int id) const override;
        virtual int GetLayer(unsigned int shapeIndex, unsigned int faceIndex = 0) const override;
        virtual bool IsConvex() const override;
        virtual bool IsConvex(unsigned int id) const override;
        virtual int64_t PM_UnkFunc10(int64_t a2) override;
        virtual int64_t PM_UnkFunc11(int64_t a2) override;
        virtual int64_t PM_UnkFunc12(int64_t a2) override;
    
        MANAGED_RESOURCE_CLASS_DECLARATION(ResPhysicsMeshBullet);
    };
}
