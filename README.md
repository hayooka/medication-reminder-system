# Medication dosing and reminder system

**CE 362 Microprocessor Systems and Interfacing · Fall 2024 · American University of the Middle East (AUM), Kuwait**

## The problem

Hospital staff need to keep several patients on schedule with repeated doses, and know when each one is due and when a patient has finished the course.

## The idea

An Arduino Due tracks up to five patients with up to five doses each. Patients are registered over serial, a potentiometer sets the time between doses, and each patient gets their own buzzer, button and LED.

## How it works

- **Register a patient:** type the patient's name into a serial terminal (e.g. PuTTY) connected to `Serial1`. The patient takes the first free slot (max 5). The delay between doses is read from the potentiometer on A1 (`analogRead × 10` ms).
- **Dose due:** when a patient's timer runs out, their buzzer sounds and the LCD shows *"Patient: <name> / take your medicin!"*.
- **Dose taken:** the patient's push button fires an interrupt that silences the buzzer, counts the dose and restarts the timer.
- **Course finished:** after 5 doses the patient's LED fades in and out (PWM), the LCD shows *DONE*, and the event is logged on `Serial`.
- **Remove a patient:** a sixth button fires an interrupt that frees the slot for the next patient.

With the 10-bit ADC, the longest delay between doses is 1023 × 10 ms = 10.23 s (scaled down for the demo).

## Hardware

| Component | Arduino Due pins |
|---|---|
| 5 buzzers (one per patient) | 13, 15, 14, 16, 17 |
| 5 LEDs (PWM) | 8–12 |
| 5 dose buttons (interrupts) | 3–7 |
| Remove-patient button (interrupt) | 2 |
| Delay potentiometer | A1 |
| 16×2 LCD (4-bit) | RS 17, EN 20, D4–D7 21–24 |
| Serial terminal | Serial1 TX/RX |

## Software and tools

Arduino IDE, `LiquidCrystal` library, PuTTY for the serial terminal.

## How to run it

1. Open `src/medication_reminder/medication_reminder.ino` in the Arduino IDE.
2. Select **Arduino Due (Programming Port)** and upload.
3. Wire the components as in the table above (full pin table in the report).
4. Open a serial terminal on `Serial1` at 9600 baud and type a patient's name to register them.

## Results

Tested on the hardware: buzzers fired at the set intervals, the LEDs and LCD behaved as intended, and all five patient slots worked independently. The report also proposes a reservation mode (a FIFO queue for patients beyond five) and cheaper component swaps (I2C LCD, Arduino Mega, KY-012 buzzer/LED).

## Figures

**Program flowchart**

![Program flowchart](images/flowchart.jpg)

## Team

- Reemas Alsubaiei
- Farah Alhayek

Instructor: Ms. Sara Mahmoud

## What's in this repo

| Path | What it is |
|---|---|
| `src/medication_reminder/medication_reminder.ino` | Arduino sketch |
| `docs/report.pdf` | Report: pin design, constraints, ADC analysis, flowchart, reservation-mode proposal |
| `images/` | Photos, plots, diagrams and screenshots |

## License

Code is under the [MIT License](LICENSE). Reports, slides and figures in `docs/`, `circuits/` and `images/` are under [CC BY 4.0](docs/LICENSE).

Student ID numbers have been removed from the published reports, slides and figures.

---
Part of [Farah AlHayek's portfolio](https://hayooka.github.io/#coursework).
