## Overview

Sensors are a controller [[Capabilities|capability]] that allows the controller to detect where trains are on the track. The controller typically has some native ability to trigger a [[Routes|route]] or [[Actuators|actuator]] when a sensor is occupied. They can also be used as a condition in the automation framework.

## Sensor Hardware

There are two main ways to detect a train on the track

* Current sensors
* IR sensors

The latter tends to be simpler, but requires more significant modification to the tracks.

Theres's two approaches to connecting these to your controller

* Directly, via GPIO
* Through a decoder, like [[#S88 Decoders|S88]]

NFC can also be used to detect which train is present at a given position, but this is rare.

## S88 Decoders

S88 is a protocol used to communicate between a decoder and a controller and sensors. It is the protocol used by Märklin controllers. It's incredibly simple, and just uses standard shift registers. this allows multiple modules to be daisy chained together.

## GPIO

Controllers like the [[DCC-EX]] and [[Raspberry Pi]] with the [[Layout/GPIO|GPIO]] capability can directly read sensor values via their GPIO. This is the simplest solution when you have a small enough layout that does not require many modules, or large distances between the controller and sensors.
