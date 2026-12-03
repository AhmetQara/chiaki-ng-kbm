// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL
#include <kbmdriving.h>
#include <cstdio>
#include <limits>

static int failures = 0;
#define CHECK(x) do { if(!(x)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #x); ++failures; } } while(0)

int main()
{
    using namespace KbmDriving;
    auto gas = [](int64_t elapsed, bool boost = false, bool smooth = true, bool ramp = true) {
        return Throttle(true, true, boost, 0, 35, ramp, smooth, 4500, elapsed);
    };
    CHECK(gas(0) == 89);
    CHECK(gas(2250) == 172);
    CHECK(gas(4500) == 255);
    CHECK(gas(9000) == 255);
    CHECK(gas(-1) == 89);
    CHECK(gas(4499, false, false) == 89);
    CHECK(gas(4500, false, false) == 255);
    CHECK(gas(9000, false, true, false) == 89);
    CHECK(gas(1250, true) == 255);
    CHECK(gas(2250, false) == 172); // Releasing boost preserves elapsed ramp time.
    CHECK(Throttle(false, true, true, 200, 35, true, true, 4500, 4500) == 0);
    CHECK(Throttle(true, false, true, 0, 35, true, true, 4500, 4500) == 0);
    CHECK(Throttle(true, false, false, 172, 35, true, true, 4500, -1) == 172);
    CHECK(Throttle(true, true, false, 200, 35, true, true, 4500, 0) == 200);
    CHECK(Throttle(true, false, true, 172, 35, true, true, 4500, -1) == 255);
    CHECK(Throttle(true, false, false, 172, 35, true, true, 4500, -1) == 172);
    CHECK(Throttle(true, true, false, 0, -50, false, true, 4500, 0) == 0);
    CHECK(Throttle(true, true, false, 0, 150, false, true, 4500, 0) == 255);
    CHECK(Throttle(true, true, false, 0, 35, true, false, 0, 499) == 89);
    CHECK(Throttle(true, true, false, 0, 35, true, false, 0, 500) == 255);
    CHECK(Throttle(true, true, false, 0, 35, true, false, 50000, 10000) == 255);

    ChiakiControllerState state = {};
    CHECK(!CancelHold(state, false, false));
    CHECK(CancelHold(state, true, false));
    CHECK(CancelHold(state, false, true));
    for(auto button : { CHIAKI_CONTROLLER_BUTTON_CROSS, CHIAKI_CONTROLLER_BUTTON_PYRAMID,
        CHIAKI_CONTROLLER_BUTTON_OPTIONS, CHIAKI_CONTROLLER_BUTTON_PS, CHIAKI_CONTROLLER_BUTTON_TOUCHPAD })
    {
        state.buttons = button;
        CHECK(CancelHold(state, false, false));
    }
    state.buttons = CHIAKI_CONTROLLER_BUTTON_R1; // Shooting must remain possible.
    CHECK(!CancelHold(state, false, false));
    state.buttons = 0;
    state.l2_state = 1; // Even the smallest physical/mouse/touch brake cancels.
    CHECK(CancelHold(state, false, false));
    CHECK(PhysicalInput(state));
    state.l2_state = 0;
    state.right_x = 4096;
    CHECK(!PhysicalInput(state));
    state.right_x = -4097;
    CHECK(PhysicalInput(state));
    state.right_x = 0;
    state.r2_state = 1;
    CHECK(PhysicalInput(state));

    InputState inputs;
    inputs.accelerating = inputs.boost = inputs.horn = true;
    inputs.held = 172;
    inputs.Reset();
    CHECK(!inputs.accelerating && !inputs.braking && !inputs.boost && !inputs.horn && !inputs.held);
    state = {};
    for(int cause = 0; cause < 4; ++cause)
    {
        inputs.held = 172;
        inputs.braking = cause == 0;
        state.l2_state = cause == 1 ? 1 : 0;
        CHECK(inputs.Cancel(state, cause == 2, cause == 3));
        CHECK(inputs.held == 0);
        inputs.braking = false;
        state = {};
        CHECK(!inputs.Cancel(state, false, false));
        CHECK(inputs.held == 0); // Releasing brake/closing menu never restores hold.
    }

    CHECK(MouseProfile(false, false) == 0);
    CHECK(MouseProfile(false, true) == 2);
    CHECK(MouseProfile(true, true) == 1);
    CHECK(MouseProfile(true, false) == 1);
    CHECK(Sensitivity(100, 15) == 40);
    CHECK(Sensitivity(-1, 15) == 0.05);
    CHECK(Sensitivity(35.5, 15) == 35.5);
    CHECK(Sensitivity(std::numeric_limits<double>::quiet_NaN(), 15) == 15);
    CHECK(Sensitivity(std::numeric_limits<double>::infinity(), 20) == 20);
    if(failures) return 1;
    std::puts("KBM driving policy checks passed.");
    return 0;
}
