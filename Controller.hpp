#pragma once
#include <string>
#include <cstdint>
#include <memory>
#include "AutomationRule.hpp"
#include "Device.hpp"

class Controller
{
private:
	static constexpr std::size_t MAX_DEVICES = 10;
	std::string m_name{};
	AutomationRule m_rule;
	std::weak_ptr<Device> m_devices[MAX_DEVICES]{};
	std::uint32_t m_devicesCount{};

public:
	Controller() = delete;
	Controller(std::string name, double params);
	~Controller();

	bool AddDevice(const std::shared_ptr<Device>& device);
	bool RemoveDevice(const std::shared_ptr<Device>& device);
	bool TurnOnDevice(const std::shared_ptr<Device>& device);
	bool TurnOffDevice(const std::shared_ptr<Device>& device);
	void PrintAllDevices() const;
	void PrintConfig();
	double GetTotalPower() const;
};
