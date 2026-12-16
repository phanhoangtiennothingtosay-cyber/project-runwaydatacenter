#pragma once

namespace runway::presentation {

// Architectural boundary only. A concrete graphics backend is intentionally
// not selected in the initial scaffold.
//
// Future implementations should consume presentation data and must not own
// or mutate simulation/business state.
class IRenderer {
public:
    virtual ~IRenderer() = default;

    virtual void begin_frame() = 0;
    virtual void render_frame() = 0;
    virtual void end_frame() = 0;
};

} // namespace runway::presentation
