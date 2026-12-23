#include "smart_parking_fsm.h"

void ParkingGate_Init(ParkingGateContext_t *ctx)
{
    ctx->state = STATE_IDLE_MONITORING;
    ctx->servo_ccr1 = GATE_SERVO_CLOSED_CCR1;
    ctx->last_vehicle_ms = 0U;
    ctx->last_quake_ms = 0U;
    ctx->gate_open = false;
    ctx->alarm_active = false;
}

void ParkingGate_Step(ParkingGateContext_t *ctx,
                      const SensorSnapshot_t *sensors,
                      uint32_t now_ms)
{
    /* Highest priority: seismic safety override keeps barrier open */
    if (sensors->vibration_delta_g >= EARTHQUAKE_THRESHOLD_G) {
        ctx->state = STATE_EARTHQUAKE_EMERGENCY;
        ctx->last_quake_ms = now_ms;
        ctx->gate_open = true;
        ctx->alarm_active = true;
        ctx->servo_ccr1 = GATE_SERVO_OPEN_CCR1;
        return;
    }

    if (ctx->state == STATE_EARTHQUAKE_EMERGENCY) {
        if ((now_ms - ctx->last_quake_ms) < EARTHQUAKE_HOLD_MS) {
            ctx->gate_open = true;
            ctx->alarm_active = true;
            ctx->servo_ccr1 = GATE_SERVO_OPEN_CCR1;
            return;
        }
        ctx->alarm_active = false;
        ctx->state = STATE_IDLE_MONITORING;
    }

    /* Normal vehicle detection logic with hold timeout */
    if (sensors->distance_cm > 0.0f && sensors->distance_cm <= VEHICLE_DETECT_CM) {
        ctx->state = STATE_VEHICLE_DETECTED;
        ctx->last_vehicle_ms = now_ms;
        ctx->gate_open = true;
        ctx->servo_ccr1 = GATE_SERVO_OPEN_CCR1;
        return;
    }

    if (ctx->state == STATE_VEHICLE_DETECTED) {
        if ((now_ms - ctx->last_vehicle_ms) < VEHICLE_HOLD_MS) {
            ctx->gate_open = true;
            ctx->servo_ccr1 = GATE_SERVO_OPEN_CCR1;
            return;
        }
        ctx->state = STATE_IDLE_MONITORING;
    }

    ctx->gate_open = false;
    ctx->alarm_active = false;
    ctx->servo_ccr1 = GATE_SERVO_CLOSED_CCR1;
}
