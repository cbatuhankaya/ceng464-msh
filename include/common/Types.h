#ifndef MSH_COMMON_TYPES_H
#define MSH_COMMON_TYPES_H

enum DeviceType {
    DEV_LIGHT = 0,
    DEV_CAMERA,
    DEV_TV,
    DEV_SOUND,
    DEV_SMOKE_DETECTOR,
    DEV_GAS_DETECTOR,
    DEV_ALARM
};

enum ModeType {
    MODE_NORMAL = 0,
    MODE_EVENING,
    MODE_PARTY,
    MODE_CINEMA
};

enum StateType {
    STATE_NORMAL = 0,
    STATE_HIGH_PERF,
    STATE_LOW_POWER,
    STATE_SLEEP
};

enum NotificationType {
    NOTIFY_LOG = 0,
    NOTIFY_ALARM,
    NOTIFY_SMS
};

#endif // MSH_COMMON_TYPES_H
