namespace SmartHouse;

public class AutomationRule
{
    public string Name { get; }
    public double MaxPower { get; }

    public AutomationRule(string name, double maxPower)
    {
        Name = name;
        MaxPower = maxPower;
    }

    public bool CheckFreePowerToTurnOn(Device device, double totalPower)
    {
        return device.Power + totalPower <= MaxPower;
    }

    public override string ToString() => $"Правило '{Name}' (макс. мощность: {MaxPower} Вт)";
}
