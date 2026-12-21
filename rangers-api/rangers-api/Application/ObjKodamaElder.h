#pragma once

namespace app {
    class ObjKodamaElderInfo : public hh::game::ObjInfo {
    public:
        hh::gfx::ResModel* model;
        hh::anim::ResSkeleton* skeleton;
        hh::fnd::Reference<hh::anim::AsmResourceManager> asmResManager;
        hh::animeff::ResParticleLocation* effdb;

        virtual void Load() override;
        virtual void Initialize(hh::game::GameManager* gameManager) override;
        virtual const char* GetInfoName() override;

        OBJINFO_CLASS_DECLARATION(ObjKodamaElderInfo);
    };

    class ObjKodamaElder : public hh::game::GameObject, public game::ContactListener {
    public:
        int64_t qword250;

        virtual bool ProcessMessage(hh::fnd::Message& message) override;
		virtual void AddCallback(hh::game::GameManager* gameManager) override;
        virtual void OnContact() override;
        
        GAMEOBJECT_CLASS_DECLARATION(ObjKodamaElder);
    };
}
