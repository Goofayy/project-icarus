# Project Icarus display functions

//This assignment was largely assisted by AI; however, all parts were read over and understood (modestly) by me.

This Arduino Uno sketch uses the four binary LEDs, LCD, and target dial in the supplied ENGR 2304 Tinkercad circuit. The countdown appears on the LCD, the LEDs, and the Serial Monitor. The dial reading and countdown operate independently.

[Open the Tinkercad circuit](https://www.tinkercad.com/things/irqQiRmQrUx-copy-of-engr-2304-final-project/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard%2Fdesigns%2Fall)

## Run the simulation

1. Select **Start Simulation**. The LCD displays **Countdown: 5** and the four LEDs display the number in binary. The count advances once per simulated second.
2. At zero, the LEDs turn off and the LCD keeps showing **Display complete**.
3. To replay, open **Code** and expand **Serial Monitor**, enter `C`, then select **Send** or press Enter. Send `R` to read the target dial as a raw ADC value. Send any other character to see the available commands.

The sketch uses the Adafruit LiquidCrystal library for the circuit’s LCD. It implements the display and raw dial reading only. Compressor regulation and launch actuation are outside the scope of this sketch.
