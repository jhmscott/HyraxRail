Controllers, a term used interchangeably with command stations, are the physical hardware that allow the app to control the components of the layout. This section documents how each controller is implemented within the app.

## Framework Overview

Each controller model is implemented as it's own class. As a minimum, they must inherit from the [`ControllerBase`](vscode://file/{code-root}/../src/cpp/control/controllers/base.hpp:79) class. They can additionally inherit from classes within the layout framework that correspond to a capability. Each derived controller class must also include a call to the  `CONTROLLER_DEFINE()` macro. This generates the boiler plate to create a [[#Controller Meta Class|meta-class]] instance for the controller type.

## Controller Meta Class

The controller meta class provides the following metadata about the controller model:

- Type name (this is the same as the name of the class)
- Friendly name (used in UI)
- Supported protocols
- Supported [[Capabilities]]

## Controller Models

The following controller models are either implemented, or in the process of being implemented:

| **Manufacturer**                                            | **Model**                                                                      | **Github Issue**                                       | Class                                                                                      |
| ----------------------------------------------------------- | ------------------------------------------------------------------------------ | ------------------------------------------------------ | ------------------------------------------------------------------------------------------ |
| Märklin                                                     | CS1 (60212)                                                                    | N/A                                                    | [`MarklinCS1`](vscode://file/{code-root}/../src/cpp/control/controllers/marklincs1.hpp:31) |
| DCC-EX                                                      | [[DCC-EX\|Ex-Command Station]]<br>(Also just called DCC-EX) | [#4](https://github.com/jhmscott/HyraxRail/issues/4)   |                                                                                            |
| Digitrax                                                    | PR4                                                                            | [#3](https://github.com/jhmscott/HyraxRail/issues/3)   |                                                                                            |
| [[Raspberry Pi\|Raspberry Pi]]<sub>1</sub> | _Various_                                                                      | [#21](https://github.com/jhmscott/HyraxRail/issues/21) |                                                                                            |

<sub>1</sub>Control of Sensors and Actuators is implemented via the Raspberry Pi's [[Platforms/Raspberry Pi/GPIO]] pins.

These Controllers posses the following [[Capabilities]]:

|        | Locomotive | [[Actuators]] | [[Routes]] | Estop | [[Sensors]] | Programming Track | [[Layout/GPIO\|GPIO]] |
| ------ | ---------- | ------------- | ---------- | ----- | ----------- | ----------------- | --------------------- |
| CS1    | *          | *             | *          | *     | *           | <sub>1</sub>      |                       |
| DCC-Ex | *          | *             | *          | *     | *           | *                 | *                     |
| PR4    | *          |               |            | *     |             | *                 |                       |
| RPi    |            | *             |            |       | *           |                   | *                     |

<sub>1</sub> The Märklin CS1 has a programming track, but the version of the ECoS Protocol it uses does not expose it.
