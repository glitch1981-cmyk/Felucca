#include <assert.h>
#include <string.h>
#include "../include/lxr_fm1_automation_bridge.h"
#include "../include/MidiParser.h"

typedef struct {
    uint8_t calls;
    uint8_t accept;
    uint8_t status;
    uint8_t data1;
    uint8_t value;
    uint8_t notifications;
    uint16_t parameter_number;
} mock_t;

static uint8_t dispatch(void *context,
                        const lxr_fm1_seq_automation_message_t *message,
                        uint8_t value)
{
    mock_t *m = (mock_t *)context;
    ++m->calls;
    m->status = message->status;
    m->data1 = message->data1;
    m->value = value;
    return m->accept;
}
static void notify(void *context, uint16_t parameter_number)
{
    mock_t *m = (mock_t *)context;
    ++m->notifications;
    m->parameter_number = parameter_number;
}

int main(void)
{
    uint8_t originals[LXR_FM1_MIDI_CC_VALUE_COUNT] = {0};
    lxr_fm1_automation_bridge_t bridge;
    mock_t mock;
    memset(&mock, 0, sizeof(mock));
    mock.accept = 1u;
    bridge.original_cc_values = originals;
    bridge.dispatch = dispatch;
    bridge.notify = notify;
    bridge.context = &mock;

    /* CC destination 10 -> data1 10, parser param 9, baseline slot 10. */
    assert(lxr_fm1_automation_bridge_apply(&bridge, 0, 0, 10, 73));
    assert(originals[10] == 73);
    assert(mock.status == LXR_SEQ_AUTOMATION_MIDI_CC && mock.data1 == 10);
    assert(mock.value == 73 && mock.parameter_number == 9);

    /* Restore dispatches saved value and does not overwrite the baseline. */
    lxr_fm1_automation_bridge_restore(&bridge, 0, 0, 10);
    assert(mock.calls == 2 && mock.value == 73 && originals[10] == 73);
    assert(mock.parameter_number == 9);

    /* CC2 destination 200 -> data1 72, parser param/baseline slot 200. */
    assert(lxr_fm1_automation_bridge_apply(&bridge, 0, 1, 200, 41));
    assert(originals[200] == 41);
    assert(mock.status == LXR_SEQ_AUTOMATION_MIDI_CC2 && mock.data1 == 72);
    assert(mock.parameter_number == 200 && mock.value == 41);

    /* A target rejected by the real DSP setter must not update baseline or notify. */
    {
        const uint8_t calls = mock.calls;
        const uint8_t notifications = mock.notifications;
        originals[10] = 19u;
        mock.accept = 0u;
        assert(!lxr_fm1_automation_bridge_apply(&bridge, 0, 0, 10, 99));
        assert(originals[10] == 19u);
        assert(mock.calls == (uint8_t)(calls + 1u));
        assert(mock.notifications == notifications);
    }

    /* Invalid restore sentinels must be rejected before reading the baseline table. */
    {
        const uint8_t calls = mock.calls;
        const uint8_t notifications = mock.notifications;
        lxr_fm1_automation_bridge_restore(&bridge, 0, 0, LXR_SEQ_NO_AUTOMATION);
        assert(mock.calls == calls && mock.notifications == notifications);
    }

    /* Special velocity target selectors are rejected before dispatch. */
    {
        const uint8_t calls = mock.calls;
        const uint8_t notifications = mock.notifications;
        assert(!lxr_fm1_automation_bridge_apply(&bridge, 0, 0, 150, 99));
        assert(mock.calls == calls && mock.notifications == notifications);
    }
    return 0;
}
