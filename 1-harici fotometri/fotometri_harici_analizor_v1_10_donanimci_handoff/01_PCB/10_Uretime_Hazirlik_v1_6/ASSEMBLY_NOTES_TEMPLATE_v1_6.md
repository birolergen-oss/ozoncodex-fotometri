# PCB Assembly Notes Template v1.6

## Critical components

- U2: OPA2188AIDR, SOIC-8. Alternate part only with engineering approval.
- Photodiode: Hamamatsu S12742-254 or approved equivalent. Orientation must be verified manually.
- Rf feedback resistors: high value, low leakage, low voltage coefficient preferred.
- Cf capacitors: C0G/NP0 preferred.
- Analog LDO and bypass capacitors must be placed as designed.

## Assembly controls

- Analog frontend area must be clean and dry.
- Avoid hand flux residue around photodiode and TIA input.
- If conformal coating is used, mask connectors/test points and verify compatibility with high impedance nodes.
- Photodiode mechanical alignment must be done after PCB assembly or with dedicated fixture.

## First article inspection

- Check polarity/orientation: photodiode, TVS, LDO, opamp, MCU.
- Verify resistor values: Rf options, ADC series resistors, dividers.
- Verify capacitor values: Cf, ADC 100 nF, LDO caps.
- Verify connector pinout against ICD.
- Record board serial number and firmware version.
