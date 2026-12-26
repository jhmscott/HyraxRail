/**
 * @file        automation/sensor.cpp
 * @brief       Form fields for sensor automation condition
 * @author      Justin Scott
 * @date        2026-11-07
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <names.hpp>

#include <ui/app/clock/sensor.hpp>

#include <ui/core/utils.hpp>

#include <QFormLayout>

namespace ui::clock
{

SensorConditionForm::SensorConditionForm (control::ControllerManager& controllers, QWidget* parent) :
    ConditionForm (parent)
    {
    m_layout = new QFormLayout{ this };

    m_modules       = new core::TieredDropdown{ this };
    m_ports         = new QComboBox{ this };
    m_conditions    = new QComboBox{ this };

    m_modules   ->setObjectName (OBJNAME_SENSOR_CONDFORM_MODULES);
    m_ports     ->setObjectName (OBJNAME_SENSOR_CONDFORM_PORTS);
    m_conditions->setObjectName (OBJNAME_SENSOR_CONDFORM_CONDITIONS);

    m_layout->addRow (new QLabel{ this }, m_modules);
    m_layout->addRow (new QLabel{ this }, m_ports);
    m_layout->addRow (new QLabel{ this }, m_conditions);

    for (const control::ControllerBase& controller : controllers)
        {
        if (controller.getMetaClass ().hasCapability (control::CAPABILITY_SENSOR))
            {
            m_modules->addParentItem (controller.getFriendlyName ().c_str ());

            for (const layout::SensorModule& sensor : controller.getSensors ())
                {
                m_modules->addChildItem (sensor.getName ().c_str (),
                                         QVariant::fromValue (sensor));
                }
            }
        }

    fillPorts ();
    fillConditions ();
    setFormLabels ();

    connect (m_modules,
            &QComboBox::currentIndexChanged,
             this,
            &SensorConditionForm::onModuleChange);

    setLayout (m_layout);
    }

control::AutomationCondition* SensorConditionForm::getCondition () const
    {
    auto sensor     = m_modules->currentData ().value<layout::SensorModule> ();
    auto condition  = m_conditions->currentData ().value<control::AutomationSensor::condition> ();
    int  port       = m_ports->currentData ().toInt ();

    return new control::AutomationSensor{ std::move (sensor),
                                          condition,
                                          static_cast<uint8_t> (port) };
    }

void SensorConditionForm::setCondition (const control::AutomationCondition& condition)
    {
    const control::AutomationSensor& sensor = static_cast<const control::AutomationSensor&> (condition);

    core::setComboBoxIndexByUserData (*m_modules,     sensor.getModule ());
    core::setComboBoxIndexByUserData (*m_ports,       sensor.getPort ());
    core::setComboBoxIndexByUserData (*m_conditions,  sensor.getType ());
    }

void SensorConditionForm::onModuleChange ()
    {
    core::refreshComboboxItems (*m_ports,
                                  std::bind (&SensorConditionForm::fillPorts, this));

    emit inputChanged ();
    }

void SensorConditionForm::fillPorts ()
    {
    QVariant var = m_modules->currentData ();

    if (var.isValid ())
        {
        layout::SensorModule sensor = var.value<layout::SensorModule> ();

        for (size_t ii = 0; ii < sensor.size (); ++ii)
            {
            m_ports->addItem (tr ("Port %1").arg (ii), QVariant::fromValue (ii));
            }
        }
    }

void SensorConditionForm::fillConditions ()
    {
    utils::algorithm::EnumRange range{ control::AutomationSensor::NUM_CONDITIONS };

    for (control::AutomationSensor::condition cond : range)
        {
        m_conditions->addItem (control::sensorConditionText (cond), cond);
        }
    }

void SensorConditionForm::updateTexts ()
    {
    core::refreshComboboxItems (*m_ports,
                                  std::bind (&SensorConditionForm::fillPorts, this));

    core::refreshComboboxItems (*m_conditions,
                                  std::bind (&SensorConditionForm::fillConditions, this));

    setFormLabels ();
    }

void SensorConditionForm::setFormLabels ()
    {
    core::setFormRowText (*m_layout, *m_modules,   tr ("Module"));
    core::setFormRowText (*m_layout, *m_ports,     tr ("Port"));
    core::setFormRowText (*m_layout, *m_conditions,tr ("Condition"));
    }

} // namespace ui::clock
