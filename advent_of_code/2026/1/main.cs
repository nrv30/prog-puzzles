class Program
{
    static void Main()
    {
        var watch = System.Diagnostics.Stopwatch.StartNew();
        
        Dictionary<int, int> idFreq = new Dictionary<int, int>();
        foreach (string line in File.ReadLines("input.txt")) {
            int id = Int32.Parse(line.Trim());
            if (!idFreq.ContainsKey(id))
            {
                idFreq[id] = 1;
            } 
            else
            {
                idFreq[id] += 1;    
            }
        }

        var sortedKeys       = idFreq.Keys.OrderBy(id => idFreq[id]);
        var revSortedKeys    = sortedKeys.Reverse();

        Console.Out.WriteLine($"Part 1: {revSortedKeys.ElementAt(0)*revSortedKeys.ElementAt(1)*revSortedKeys.ElementAt(2)}");
        Console.Out.WriteLine($"Part 2: {sortedKeys.ElementAt(0)*sortedKeys.ElementAt(1)*sortedKeys.ElementAt(2)}");

        watch.Stop();
        var elapsedMs = watch.ElapsedMilliseconds;
        Console.Out.WriteLine($"{elapsedMs}");
    }
}