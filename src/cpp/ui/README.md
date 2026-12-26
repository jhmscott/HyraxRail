# UI : User Interface

This contains the implementation for the QWidgets UI. This module is broken down into app (the main window and it's modals), core (shared UI components), and windows (other windows).

## App

The app directory broken down by the tab within the main widget

* Actuators : Creation, configuration and operation of the actuator layout component.
* Clock : Fast clock and automation UI.
* Common : Common UI utilities, not specific to a tab, or even to model train operation in general.
* Config : Miscellaneous settings, including creation of controllers.
* Routes : Creation, configuration and operation of the route layout component.
* Sensors : Interface to view the state of sensors and configure notifications.
* Trains : Interface to control the speed and function of locomotives.

## Rules

Only guideline is to use the QWidgets framework to build UI components. For the core module, it should only depend on utils, not layout or control, in case it needs to be separated for other apps.
