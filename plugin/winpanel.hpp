class Panel final : public CPluginView {
    std::shared_ptr<lx::Window> ui;
    std::shared_ptr<lx::Bank> bank;
    lx::Edit edit;
    std::shared_ptr<int> zoom;

  public:
    Panel(std::shared_ptr<lx::Bank> b, std::shared_ptr<int> z, lx::Edit e) : bank(b), edit(e), zoom(z) {
        setRect(ViewRect(0, 0, lx::Width, lx::Height));
    }
    ~Panel() override {
        if (ui)
            ui->close();
    }
    tresult PLUGIN_API isPlatformTypeSupported(FIDString t) override {
        return t && !strcmp(t, kPlatformTypeHWND) ? kResultTrue : kResultFalse;
    }
    tresult PLUGIN_API attached(void *p, FIDString t) override {
        if (!p || ui || isPlatformTypeSupported(t) != kResultTrue)
            return kResultFalse;
        auto w = std::make_shared<lx::Window>(bank, edit, zoom);
        if (!w->attach(static_cast<HWND>(p)))
            return kResultFalse;
        ui = std::move(w);
        return CPluginView::attached(p, t);
    }
    tresult PLUGIN_API removed() override {
        if (ui)
            ui->close();
        ui.reset();
        return CPluginView::removed();
    }
};
