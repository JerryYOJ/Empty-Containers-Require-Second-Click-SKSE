class EmptyContainerDoubleClick {

public:
    static void Install();
protected:
    static bool Activate(RE::TESObjectCONT* thiz, RE::TESObjectREFR* a_targetRef, RE::TESObjectREFR* a_activatorRef, std::uint8_t a_arg3, RE::TESBoundObject* a_object, std::int32_t a_targetCount);

private:
    EmptyContainerDoubleClick() = delete;
    EmptyContainerDoubleClick(const EmptyContainerDoubleClick&) = delete;
    EmptyContainerDoubleClick(EmptyContainerDoubleClick&&) = delete;
    ~EmptyContainerDoubleClick() = delete;

    EmptyContainerDoubleClick& operator=(const EmptyContainerDoubleClick&) = delete;
    EmptyContainerDoubleClick& operator=(EmptyContainerDoubleClick&&) = delete;

    inline static REL::Relocation<decltype(Activate)> _Activate;
};