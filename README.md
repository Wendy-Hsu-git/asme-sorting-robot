# ASME Taiwan Student Design Competition — Sorting &amp; Packaging Robot

**2025 · 3-Person Team**  
Built an automated assembly-line sorting and packaging entry for the ASME Taiwan Student Design Competition.

<p align="center">
  <a href="https://youtu.be/tMrN1v3egpw" target="_blank">
    <img height="380" alt="ASME sorting and packaging line" src="https://github.com/user-attachments/assets/df7b8548-7262-4f40-a626-41367a5a247e" />
  </a>
</p>
<p align="center">
  <sub>▲ Click the image above to watch the test run on YouTube: <a href="https://youtu.be/tMrN1v3egpw">youtu.be/tMrN1v3egpw</a></sub>
</p>

---

## My Role &amp; Hardware Setup

Within our 3-person team, I was responsible for **Arduino-based motor control, circuit configuration, and hardware wiring**. I programmed and wired three MG996R servo motors to handle different mechanical tasks.

Since the rules only allowed a single switch flip to start the run with no manual intervention afterward, I designed the code as a two-state ( `ON `/  `OFF `) automated sequence to control three MG996R servo motors over PWM pins.

How I Designed the Code for Competition Rules

• **Single-Flip Automation ( `ON ` State):** Because we couldn't touch the machine once the match started, flipping the switch ON triggers a self-contained timed sequence ( `delay() `), chaining the rail deployment and ball feeding automatically without needing external sensors or extra inputs.

• **Switch Debouncing:** Used  `INPUT_PULLUP ` with a 50ms double-read check so mechanical bounce from flipping the switch wouldn't cause false triggers at the start of a run.

• **End-of-Run Reset ( `OFF ` State):** To make pre-match setup and post-run recovery fast, flipping the switch back to  `OFF ` triggers the  `else ` branch—automatically stopping the continuous servo and rotating both gates back to their locked starting angles (90° and 0°).

• **Preventing Jitter:** Called detach() right after each servo finished moving to keep them from jittering and drawing extra current while waiting.

**How the Motors Operate**

• **Slide Rail Gate (Servo 1):** Moves first when switched  `ON `, turning from 90° to 180° (0.5s delay) to release a rope latch so the slide rail can extend within size limits.

• **Feeder Gate (Servo 2):** Opens right after the rail deploys, rotating from 0° to 90° to let the poured balls drop in and staying open for the rest of the cycle.

• **Ball Separator (Continuous Servo 3):** Runs at the same time as the feeder gate. It spins forward for 15 seconds to feed balls out one by one, then reverses for 5 seconds to clear any leftover balls before stopping.

You can see the whole setup running in the video above.

<table>
  <tr>
    <td align="center" width="50%">
      <img width="100%" alt="ASME wiring setup" src="https://github.com/user-attachments/assets/b0e1eeb7-7327-4232-8690-5379c9871393" />
      <br />
      <sub>Arduino motor control &amp; circuit wiring setup</sub>
    </td>
    <td align="center" width="50%">
      <img width="100%" alt="ASME team group photo" src="https://github.com/user-attachments/assets/92c061e7-861c-47ff-be68-c81c934faa02" />
      <br />
      <sub>Team photo during competition assembly</sub>
    </td>
  </tr>
</table>

