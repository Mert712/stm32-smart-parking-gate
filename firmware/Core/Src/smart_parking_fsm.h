#ifndef SMART_PARKING_FSM_H
#define SMART_PARKING_FSM_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    STATE_IDLE_MONITORING = 0,
    STATE_VEHICLE_DETECTED,
    STATE_EARTHQUAKE_EMERGENCY
} ParkingGateState_t;

typedef struct {
    float distance_cm;
    float temperature_c;
    float humidity_pct;
    float vibration_delta_g;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
} SensorSnapshot_t;

typedef struct {
    ParkingGateState_t state;
    uint16_t servo_ccr1;
    uint32_t last_vehicle_ms;
    uint32_t last_quake_ms;
    bool gate_open;
    bool alarm_active;
} ParkingGateContext_t;

/* Default hardware thresholds & TIM3 PWM pulse values (CCR1: 50-100) */
#define GATE_SERVO_CLOSED_CCR1      50U
#define GATE_SERVO_OPEN_CCR1        100U
#define VEHICLE_DETECT_CM           15.0f
#define VEHICLE_HOLD_MS             3000U
#define EARTHQUAKE_THRESHOLD_G      0.45f
#define EARTHQUAKE_HOLD_MS          5000U

void ParkingGate_Init(ParkingGateContext_t *ctx);
void ParkingGate_Step(ParkingGateContext_t *ctx,
                      const SensorSnapshot_t *sensors,
                      uint32_t now_ms);

#endif /* SMART_PARKING_FSM_H */
