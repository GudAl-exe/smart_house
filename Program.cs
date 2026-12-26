using System.Runtime.CompilerServices;
using System.Text;
using SmartHouse;

Console.OutputEncoding = Encoding.UTF8;
Console.WriteLine("====== Lab #3 (Part 1). Smart House (C#) ======\n");

// 1. Основной сценарий: композиция, агрегация и проверка правила
var tv = new Device("TV", 120.0);
var lamp = new Device("Lamp", 50.0);

var controller = new Controller("Main Controller", 160.0);
controller.PrintConfig();

controller.AddDevice(tv);
controller.AddDevice(lamp);
controller.PrintAllDevices();

controller.TurnOnDevice(tv);   // 120 <= 160 -> ВКЛ
controller.TurnOnDevice(lamp); // 120 + 50 > 160 -> срабатывание правила (не включится)
controller.TurnOffDevice(tv);
controller.TurnOnDevice(lamp); // 0 + 50 <= 160 -> ВКЛ
controller.RemoveDevice(lamp);

// 2. Демонстрация: ссылки (class) и копии (struct)
Console.WriteLine("\n--- Ссылки (class) против копий (struct) ---");
var firstDevice = new Device("Heater", 1000.0);
var secondRef = firstDevice; // Копируется ссылка на тот же объект в куче
secondRef.TurnOn();
Console.WriteLine($"firstDevice после изменения secondRef: {firstDevice}"); // Тоже ВКЛ!

var readingA = new PowerReading { Watts = 250.0, TariffZone = 1 };
var readingB = readingA; // Копируется всё значение целиком
readingB.Watts = 500.0;
Console.WriteLine($"readingA.Watts: {readingA.Watts}, readingB.Watts: {readingB.Watts}"); // 250 и 500

// 3. Демонстрация: освобождение ресурса без деструктора (IDisposable + using)
Console.WriteLine("\n--- Освобождение ресурса (using) ---");
using (var log = new ActionLog("Учёт энергии"))
{
    log.Write($"Состояние контроллера: {controller}");
} // Dispose() вызывается автоматически здесь

// 4. Демонстрация: сборщик мусора (GC)
Console.WriteLine("\n--- Работа сборщика мусора ---");
[MethodImpl(MethodImplOptions.NoInlining)]
static WeakReference<Device> CreateTemporaryDevice()
{
    var temp = new Device("Temporary Sensor", 15.0);
    return new WeakReference<Device>(temp);
}

var watcher = CreateTemporaryDevice();
Console.WriteLine($"Объект жив до сборки мусора: {watcher.TryGetTarget(out _)}");
GC.Collect();
GC.WaitForPendingFinalizers();
Console.WriteLine($"Объект жив после сборки мусора: {watcher.TryGetTarget(out _)}");
