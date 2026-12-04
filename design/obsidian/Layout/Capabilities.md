## Overview

A capability refers to a feature that a [[Controllers|Controller]] can have. It typically corresponds to a type of component that a controller can manage.  If a given controller model supports a capability, it subclasses that capability's controller.

## Virtual Controllers

Many capabilities can be implemented in software, given the requisite capability exists in hardware. For example, a route controller can be implemented on the app side, if the command station supports actuators in hardware. Any changes made have to be stored and synchronized using the Settings and Sync frameworks, so a controller side "hardware capability". Given that, the virtual controller is never used if that capability exists in hardware. The following flow control can be generalized for any virtual capability type:

```mermaid
flowchart LR
	hasCapability{"Does the Controller Support the Capability Natively?"}
	hasDependency{"Does the Controller Support the Dependent Capability Type"}
	useHardware["Use the Native Hardware Capability"]
	useSoftware["Use the Virtual/Software Controller on the App"]
	noCapability["Capability is not available with this Controller"]
	
	hasCapability -- Yes --> useHardware
	hasCapability -- No --> hasDependency
	
	hasDependency -- Yes --> useSoftware
	hasDependency -- No --> noCapability
```

All virtual controller classes need to inherit from [`VirtualControllerBase`](vscode://file/{code-root}/../src/cpp/layout/virtual/base.hpp:18) along with their respective capability class. This allows the [`ControllerBase`](vscode://file/{code-root}/../src/cpp/control/controllers/base.hpp:79) to store them as an array of pointers, and provides a common interface for store and loading settings.

## Available Capabilities

| Capability     | ``controllerCapability`` | Controller Type                                                                          | Component Type                                                                 | [[#Virtual Controllers\|VirtualController]]                                                           | Dependency |
| -------------- | ------------------------ | ---------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------ | ----------------------------------------------------------------------------------------------------- | ---------- |
| Locomotive     | `CAPABILITY_LOCOMOTIVE`  | [`LocomotiveController`](vscode://file/{code-root}/../src/cpp/layout/locomotive.hpp:373) | [`Locomotive`](vscode://file/{code-root}/../src/cpp/layout/locomotive.hpp:175) | N/A                                                                                                   | N/A        |
| [[Actuators]]  | `CAPABILITY_ACTUATOR`    | [`ActuatorController`](vscode://file/{code-root}/../src/cpp/layout/actuator.hpp:233)     | [`Actuator`](vscode://file/{code-root}/../src/cpp/layout/actuator.hpp:74)      | N/A                                                                                                   | N/A        |
| [[Routes]]     | `CAPABILITY_ROUTE`       | [`RouteController`](vscode://file/{code-root}/../src/cpp/layout/route.hpp:175)           | [`Route`](vscode://file/{code-root}/../src/cpp/layout/route.hpp:90)            | [`VirtualRouteController`](vscode://file/{code-root}/../src/cpp/layout/virtual/vroute.hpp:19)         | Actuator   |
| Emergency Stop | `CAPABILITY_ESTOP`       | [`EmergencyStopController`](vscode://file/{code-root}/../src/cpp/layout/estop.hpp:20)    | N/A                                                                            | [`VirtualEmergencyStopController`](vscode://file/{code-root}/../src/cpp/layout/virtual/vestop.hpp:22) | Locomotive |
| [[Sensors]]    | `CAPABILITY_SENSOR`      | [`SensorController`](vscode://file/{code-root}/../src/cpp/layout/sensor.hpp:158)         | [`SensorModule`](vscode://file/{code-root}/../src/cpp/layout/sensor.hpp:68)    | N/A                                                                                                   | N/A        |
| [[GPIO]]       |                          |                                                                                          |                                                                                | N/A                                                                                                   |            |

The Controller, Component, and Virtual Controller types are all in the `layout` namespace. controllerCapability is in the `control` namespace.
