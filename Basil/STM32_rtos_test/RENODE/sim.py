from Antmicro.Renode.Logging import Logger, LogLevel

RESET = "\033[0m"
RED = "\033[31m"
GREEN = "\033[32m"
BLUE = "\033[36m"

def make_led_hook(name, color):
    def on_state_changed(led, state):
        status = "ON" if state else "OFF"
        vtime = led.GetMachine().LocalTimeSource.ElapsedVirtualTime.TotalMilliseconds
        Logger.LogAs(led, LogLevel.Info, "{}[ {:10.2f}ms ] @ {}: {} {}".format(color, vtime, name, status, RESET))
    return on_state_changed

# led names MUST MATCH the ones in the repl file
leds = [
    ("led1", "LED1 (100ms)", RED),
    ("led2", "LED2 (250ms)", GREEN),
    ("led3", "LED3 (500ms)", BLUE),
]

for led_name, label, color in leds:
    led = self.Machine["sysbus.gpioPortA." + led_name]
    led.StateChanged += make_led_hook(label, color)