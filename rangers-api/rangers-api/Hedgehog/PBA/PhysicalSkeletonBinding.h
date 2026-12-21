#pragma once

namespace hh::pba{
    class PhysicalSkeletonBinding : public hh::fnd::ReferencedObject{
    public:
        fnd::Reference<anim::ResSkeleton> targetSkeletonRes;
        fnd::Reference<pba::ResPhysicalSkeleton> physicalSkeletonRes;
        csl::ut::MoveArray<short> rigidBodyBoneIndices;
        csl::ut::MoveArray<csl::ut::MoveArray<short>> softBodyBoneIndices;

        PhysicalSkeletonBinding(csl::fnd::IAllocator* allocator, anim::ResSkeleton* skeletonRes, ResPhysicalSkeleton* pbaRes);
    };
}