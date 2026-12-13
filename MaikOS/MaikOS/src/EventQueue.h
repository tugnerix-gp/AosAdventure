// EventQueue.h
#pragma once
#include <stdint.h>
#include <CircularBuffer.hpp>

enum : uint8_t {
    TASK_EVENT_NONE = 0
};

struct TaskEvent {
    uint8_t ev;
    uint8_t param;
};

template <size_t SIZE = 8>
class EventQueue {
private:
    CircularBuffer<TaskEvent, SIZE> buffer;
    TaskEvent current_event = {TASK_EVENT_NONE, 0};

protected:
    bool pop_event() {
        if (buffer.isEmpty()) {
            current_event = {TASK_EVENT_NONE, 0}; // Setzt altes Event sauber zurück
            return false;
        }
        current_event = buffer.shift();
        return true;
    }

    uint8_t get_ev() const { return current_event.ev; }
    uint8_t get_param() const { return current_event.param; }

public:
    bool push_event(uint8_t ev, uint8_t param = 0) {
        return buffer.push({ev, param});
    }
};
