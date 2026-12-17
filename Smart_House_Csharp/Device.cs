namespace SmartHouse;

public class Device
{
    public string Name { get; }
    public double Power { get; }
    public bool IsOn { get; private set; }

    public Device(string name, double power)
    {
        Name = name;
        Power = power;
        IsOn = false;
    }

    public void TurnOn() => IsOn = true;

    public void TurnOff() => IsOn = false;

    public override string ToString() => $"{Name} ({Power} Вт) — {(IsOn ? "ВКЛ" : "ВЫКЛ")}";
}
