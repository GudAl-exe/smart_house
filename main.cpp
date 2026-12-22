#include <iostream>
#include <memory>
#include <utility>
#include "AutomationRule.hpp"
#include "Controller.hpp"
#include "Device.hpp"

int main()
{
	std::cout << "====== Lab #3. Smart House (Smart Pointers) ======\n\n";

	std::cout << "--- 1. std::unique_ptr ---\n";
	{
		auto uniqueCtrl = std::make_unique<Controller>("unique controller", 200.0);
		std::cout << "uniqueCtrl valid before move: " << (uniqueCtrl != nullptr) << '\n';

		auto movedCtrl = std::move(uniqueCtrl);
		std::cout << "uniqueCtrl valid after move: " << (uniqueCtrl != nullptr) << '\n';
		std::cout << "movedCtrl valid after move: " << (movedCtrl != nullptr) << '\n';
	} 

	std::cout << "\n--- 2. std::shared_ptr & std::weak_ptr ---\n";
	Controller mainController{ "some controller", 160.0 };

	auto device1 = std::make_shared<Device>("some device", 120.0);
	std::cout << "device1 use_count: " << device1.use_count() << '\n'; 

	mainController.AddDevice(device1);
	std::cout << "device1 use_count after AddDevice: " << device1.use_count() << '\n'; 

	{
		auto device1Copy = device1; 
		std::cout << "device1 use_count inside block: " << device1.use_count() << '\n'; 

		auto tempDevice = std::make_shared<Device>("other device", 50.0);
		mainController.AddDevice(tempDevice);
		mainController.TurnOnDevice(device1);
		mainController.TurnOnDevice(tempDevice);
		mainController.PrintAllDevices();
	} 

	std::cout << "device1 use_count after block: " << device1.use_count() << '\n'; 
	mainController.PrintAllDevices();

	std::cout << "\n--- 3. Array of unique_ptr ---\n";
	{
		std::unique_ptr<Controller> controllers[2];
		controllers[0] = std::make_unique<Controller>("array controller 1", 100.0);
		controllers[1] = std::make_unique<Controller>("array controller 2", 200.0);
	}

	std::cout << "\n--- End of main ---\n";
	return 0;
}
