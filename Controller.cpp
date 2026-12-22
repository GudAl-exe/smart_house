#include "Controller.hpp"
#include <iostream>

Controller::Controller(std::string name, double params)
	: m_name(name),
	m_rule(name, params)
{
	std::cout << "Controller created: " << m_name << '\n';
}

Controller::~Controller()
{
	std::cout << "Controller deleted: " << m_name << '\n';
}

bool Controller::AddDevice(const std::shared_ptr<Device>& device)
{
	if (!device)
	{
		return false;
	}
	if (m_devicesCount >= MAX_DEVICES)
	{
		std::cout << "Maximum exceeded.\n";
		return false;
	}
	for (std::uint32_t i = 0; i < m_devicesCount; ++i)
	{
		if (auto existing = m_devices[i].lock())
		{
			if (existing == device)
			{
				std::cout << "This device is already here.\n";
				return false;
			}
		}
	}
	m_devices[m_devicesCount] = device;
	++m_devicesCount;

	std::cout << "Device " << device->GetName() << " added.\n";
	return true;
}

bool Controller::RemoveDevice(const std::shared_ptr<Device>& device)
{
	if (!device)
	{
		return false;
	}
	for (std::uint32_t i = 0; i < m_devicesCount; ++i)
	{
		auto existing = m_devices[i].lock();
		if (existing && existing == device)
		{
			for (std::uint32_t j = i; j + 1 < m_devicesCount; ++j)
			{
				m_devices[j] = m_devices[j + 1];
			}
			m_devices[m_devicesCount - 1].reset();
			--m_devicesCount;

			std::cout << "Device " << device->GetName() << " removed.\n";
			return true;
		}
	}

	std::cout << "Device not found here.\n";
	return false;
}

bool Controller::TurnOnDevice(const std::shared_ptr<Device>& device)
{
	if (!device)
	{
		return false;
	}
	for (std::uint32_t i = 0; i < m_devicesCount; ++i)
	{
		if (auto existing = m_devices[i].lock())
		{
			if (existing == device)
			{
				if (existing->IsOn())
				{
					std::cout << "Device " << existing->GetName() << " was already turned on.\n";
					return true;
				}
				if (m_rule.CheckFreePowerToTurnOn(*existing, GetTotalPower()))
				{
					existing->TurnOn();
					std::cout << "Device " << existing->GetName() << " turned on.\n";
					return true;
				}
				std::cout << "Device " << existing->GetName() << " not turned on.\n";
				return false;
			}
		}
	}
	std::cout << "Device " << device->GetName() << " not found here.\n";
	return false;
}

bool Controller::TurnOffDevice(const std::shared_ptr<Device>& device)
{
	if (!device)
	{
		return false;
	}
	for (std::uint32_t i = 0; i < m_devicesCount; ++i)
	{
		if (auto existing = m_devices[i].lock())
		{
			if (existing == device)
			{
				if (!existing->IsOn())
				{
					std::cout << "Device " << existing->GetName() << " was already turned off.\n";
					return true;
				}
				existing->TurnOff();
				std::cout << "Device " << existing->GetName() << " turned off.\n";
				return true;
			}
		}
	}
	std::cout << "Device " << device->GetName() << " not found here.\n";
	return false;
}

double Controller::GetTotalPower() const
{
	double totalPower = 0;
	for (std::uint32_t i = 0; i < m_devicesCount; ++i)
	{
		if (auto existing = m_devices[i].lock())
		{
			if (existing->IsOn())
			{
				totalPower += existing->GetPower();
			}
		}
	}
	return totalPower;
}

void Controller::PrintAllDevices() const
{
	std::cout << "Devices list:\n";
	for (std::uint32_t i = 0; i < m_devicesCount; ++i)
	{
		if (auto existing = m_devices[i].lock())
		{
			std::cout << "Device " << i << " Name: " << existing->GetName()
				<< " Power: " << existing->GetPower() << '\n';
		}
		else
		{
			std::cout << "Device " << i << " [Expired / Deleted externally]\n";
		}
	}
}

void Controller::PrintConfig()
{
	m_rule.PrintConfig();
}
