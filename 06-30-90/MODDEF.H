/*-- Defines the list of 5B modules allowed in this implementation
     of the data collector */


struct umac_module_types umac_modtypes[MAX_MODTYPES] = {
   1, "+/- 10 mV",                              "5B30-01/5B40-01",
   2, "+/- 50 mV",                              "5B30-02/5B40-02",
   3, "+/- 100 mV",                             "5B30-03/5B40-03",
   4, "+/- 1 V",                                "5B31-01/5B41-01",
   5, "+/- 5 V",                                "5B31-02/5B41-02",
   6, "+/- 10 V",                               "5B31-03/5B41-03",

  16, "0 to 20 mA",                             "5B32-02",
  17, "4 to 20 mA",                             "5B32-01",

  32, "B Thermocouple (0 to 1800 C)",           "5B37-B-07",
  33, "E Thermocouple (0 to 900 C)",            "5B37-E-04",
  34, "J Thermocouple (-100 to 760 C)",         "5B37-J-01",
  35, "K Thermocouple (-100 to 1350 C)",        "5B37-K-02",
  36, "R Thermocouple (0 to 1750 C)",           "5B37-R-05",
  37, "S Thermocouple (0 to 1750 C)",           "5B37-S-06",
  38, "T Thermocouple (-100 to 400 C)",         "5B37-T-03",

  48, "100 Ohm, RTD -100 to 100 C",             "5B34-01",
  49, "100 Ohm, RTD 0 to 100 C",                "5B34-02",
  50, "100 Ohm, RTD 0 to 200 C",                "5B34-03",
  51, "100 Ohm, RTD 0 to 600 C",                "5B34-04",
  52, "10 Ohm Copper, RTD 10 to 120 C",         "5B34-C",
  53, "120 Ohm Nickle, RTD 120 to 300 C",       "5B34-N"
} ;

