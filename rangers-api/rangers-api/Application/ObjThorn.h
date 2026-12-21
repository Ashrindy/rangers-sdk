#pragma once

namespace app {
    class ObjThornInfo : public hh::game::ObjInfo {
    public:
        hh::gfx::ResModel* thornModel;
        hh::gfx::ResModel* baseModel;

        virtual void Initialize(hh::game::GameManager* gameManager) override;
        virtual const char* GetInfoName() override;

        OBJINFO_CLASS_DECLARATION_INLINE(ObjThornInfo)
    };

    class ObjThorn : public hh::game::GameObject {
    public:
        hh::fnd::Reference<hh::fnd::HFrame> visualsOffset;
        csl::ut::MoveArray<hh::gfx::GOCVisualModel*> thornVisualModels;
        csl::ut::MoveArray<hh::gfx::GOCVisualModel*> baseVisualModels;
        int64_t qword290;
        csl::math::Vector4 oword2A0;
        int64_t qword2B0;
        int64_t qword2B8;
        int64_t qword2C0;
        int dword2C8;

        virtual bool ProcessMessage(hh::fnd::Message& message) override;
		virtual void AddCallback(hh::game::GameManager* gameManager) override;

        GAMEOBJECT_CLASS_DECLARATION_INLINE_GET_CLASS(ObjThorn)
    };
}
