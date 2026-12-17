# APRS

Simplex direct is all that is needed for the balloon

Header is @ because we have:

- Position
- Time
- Weather

## Example

@092345z4903.50N/07201.75W_220/004g005t-07r000p000P000h50b09900wRSW

| Symbol | Meaning |
| ------------- | -------------- |
| @ | Header |
| 092345z | 9th day of the month 23:45 Zulu time |
| 4903.50N/07201.75W_220 | Coordnates and direction moving |
| 004 | Sustained one minute wind speed in mph |
| g005 | Wind gust in mph (Peak wind speed in last 5 min) |
| t-07 | Temperature in F |
| r000 | Rainfall in hundreths of an inch in the last hour |
| p000 | Rainfall in hundreths of an inch in the last 24h |
| P000 | Rainfall in hundreths of an inch since midnight |
| h50 | Relative humidity (00=100%) |
| b09900 | Pressure in tenths of millibars |
| w | Windows |
| RSW | Radioshack |

## Continued

_190123z.../g.../t074r000p000P000h48b09898

@112350z.../..._.../...g...t070h50b09900
How we would do degrees: DMm
Degree minute fraction minute
32.9345 to Dmm
32.5607N for latitude
090.2345 to Dmm
090.1407 for longitude

Ax.25 header
KJ5JSF-11>APRS,DIRECT:/190123z3246.10N/3246.20W_.../...g000t074r000p000P000h48b09898
