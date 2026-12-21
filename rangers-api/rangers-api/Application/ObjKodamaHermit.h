#pragma once

namespace app {
    class ObjKodamaHermitInfo : public hh::game::ObjInfo {
    public:
        hh::gfx::ResModel* model;
        hh::anim::ResSkeleton* skeleton;
        hh::fnd::Reference<hh::anim::AsmResourceManager> asmResManager;
        hh::animeff::ResParticleLocation* effdb;

        virtual void Load() override;
        virtual void Initialize(hh::game::GameManager* gameManager) override;
        virtual const char* GetInfoName() override;

        OBJINFO_CLASS_DECLARATION(ObjKodamaHermitInfo);
    };

    class ObjKodamaHermit : public hh::game::GameObject, public game::ContactListener, public evt::EventPlayerListener {
    public:
        char byte258;
        int dword25C;
        int64_t qword260;
        int64_t qword268;
        int qword270;
        int qword274;
        int64_t qword278;

        virtual bool ProcessMessage(hh::fnd::Message& message) override;
		virtual void AddCallback(hh::game::GameManager* gameManager) override;
		virtual void RemoveCallback(hh::game::GameManager* gameManager) override;
        virtual void OnContact() override;
        virtual void OnMessage(hh::fnd::Message* msg) override;
        
        GAMEOBJECT_CLASS_DECLARATION(ObjKodamaHermit);
    };
}
