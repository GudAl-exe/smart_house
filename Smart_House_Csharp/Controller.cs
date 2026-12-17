namespace SmartHouse;

public class Controller
{
    private const int MaxDevices = 10;
    private readonly AutomationRule _rule;
    private readonly List<Device> _devices = new();

    public string Name { get; }

    public double TotalPower => _devices.Where(d => d.IsOn).Sum(d => d.Power);

    public Controller(string name, double maxPower)
    {
        Name = name;
        _rule = new AutomationRule(name, maxPower); // Композиция: целое создаёт часть само
    }

    public bool AddDevice(Device device)
    {
        if (_devices.Count >= MaxDevices)
        {
            Console.WriteLine("Maximum exceeded.");
            return false;
        }
        if (_devices.Contains(device))
        {
            Console.WriteLine("This device is already here.");
            return false;
        }

        _devices.Add(device);
        Console.WriteLine($"Device {device.Name} added.");
        return true;
    }

    public bool RemoveDevice(Device device)
    {
        if (_devices.Remove(device))
        {
            Console.WriteLine($"Device {device.Name} removed.");
            return true;
        }
        Console.WriteLine("Device not found here.");
        return false;
    }

    public bool TurnOnDevice(Device device)
    {
        if (!_devices.Contains(device))
        {
            Console.WriteLine($"Device {device.Name} not found here.");
            return false;
        }
        if (device.IsOn)
        {
            Console.WriteLine($"Device {device.Name} was already turned on.");
            return true;
        }
        if (_rule.CheckFreePowerToTurnOn(device, TotalPower))
        {
            device.TurnOn();
            Console.WriteLine($"Device {device.Name} turned on.");
            return true;
        }

        Console.WriteLine($"Device {device.Name} not turned on (power limit exceeded).");
        return false;
    }

    public bool TurnOffDevice(Device device)
    {
        if (!_devices.Contains(device))
        {
            Console.WriteLine($"Device {device.Name} not found here.");
            return false;
        }
        if (!device.IsOn)
        {
            Console.WriteLine($"Device {device.Name} was already turned off.");
            return true;
        }

        device.TurnOff();
        Console.WriteLine($"Device {device.Name} turned off.");
        return true;
    }

    public void PrintAllDevices()
    {
        Console.WriteLine($"Devices list ({Name}):");
        for (int i = 0; i < _devices.Count; i++)
        {
            Console.WriteLine($"  [{i}] {_devices[i]}");
        }
    }

    public void PrintConfig() => Console.WriteLine(_rule);

    public override string ToString() => $"Controller '{Name}', устройств: {_devices.Count}, текущая мощность: {TotalPower} Вт";
}
