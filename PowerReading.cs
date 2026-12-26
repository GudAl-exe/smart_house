namespace SmartHouse;

public sealed class ActionLog : IDisposable
{
    private readonly string _title;

    public ActionLog(string title)
    {
        _title = title;
        Console.WriteLine($"[+] Журнал '{_title}' открыт.");
    }

    public void Write(string message) => Console.WriteLine($"  [LOG] {message}");

    public void Dispose() => Console.WriteLine($"[-] Журнал '{_title}' закрыт (ресурс освобождён).");
}

public struct PowerReading
{
    public double Watts;
    public int TariffZone;
}
