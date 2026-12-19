# Weather Balloon Research

This is the research repository for the Launchpad weather balloon project. Add any useful information in the [wiki](https://github.com/Launchpad-Incubator/weather-balloon/wiki) under the appropriate page.

## Project Links

N/A (for now - **put OnShape link here**!)

## Contributing

If you have something to add - put it on the wiki or send a pull request! Be sure to use the [formatting guide](https://github.com/Launchpad-Incubator/weather-balloon/wiki/Example-Format).

**Updates**

Discovered a problem. The transmitter was not communicated with to say the bandwidth and Transmitter frequency among other things, BW to be set at 1 (25) and TFU to be set at 144.390. TX and RX wires soldered onto their respective pins (RXD pin 16 to connect to a pi on the arduino and TXD pin 17 to also be connected to a pin on the arduino.) Protocols to communicate with the transmitter must be established. We also need to integrate the Ax.25 header to our transmissions. https://datasheet.lcsc.com/datasheet/pdf/ebc32e1500d4de3e73403dbb0f458dee.pdf?productCode=C51897911
https://www.ui-view.net/files/APRS101.pdf
