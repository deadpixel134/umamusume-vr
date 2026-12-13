using System.Text.RegularExpressions;

namespace UmaVR.Management;

// Shared by the settings UI and the updater. The immersive runtime checks the same marker.
public static class LogPolicy
{
    private static readonly HashSet<string> Names = new(StringComparer.OrdinalIgnoreCase)
    {
        "bootstrap-probe.log",
        "discovery-survey-001.log",
        "home-boundary-obs-001.log",
        "home-method-code-obs-001.log",
        "home-method-flow-obs-001.log",
        "home-render-contract-001.log",
        "home-selective-obs-001.log",
        "immersive-001.emergency.log",
        "immersive-001.emergency.previous.log",
        "immersive-001.health.log",
        "immersive-001.health.previous.log",
        "immersive-001.log",
        "immersive-001.previous.log",
        "immersive-source-survey-001.log",
        "openxr-probe-001.log",
        "source-probe-001.log",
        "stereo-008-home-owner-survey-001.log",
        "stereo-008-home-owner-survey-002.log",
        "update.log"
    };
    private static readonly Regex PerRun = new(
        @"\A(?:training-selection|training-body|outfit)-[0-9]{1,10}-[0-9]{1,20}\.jsonl\z",
        RegexOptions.CultureInvariant | RegexOptions.IgnoreCase);

    private static string Root
    {
        get
        {
            string local = Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData);
            if (!Path.IsPathFullyQualified(local)) throw new IOException("LocalAppData unavailable");
            return Path.Combine(local, "UmaVR");
        }
    }

    private static void Check(string path)
    {
        for (string? part = Path.GetFullPath(path); part != null; part = Path.GetDirectoryName(part))
        {
            try
            {
                if ((File.GetAttributes(part) & FileAttributes.ReparsePoint) != 0)
                    throw new IOException("The log location contains a link.");
            }
            catch (FileNotFoundException) { }
            catch (DirectoryNotFoundException) { }
        }
    }

    public static string DirectoryPath()
    {
        string dir = Root;
        Check(dir);
        Directory.CreateDirectory(dir);
        return dir;
    }

    private static void Write(string path, string text)
    {
        Check(path);
        string tmp = path + "." + Guid.NewGuid().ToString("N") + ".tmp";
        try
        {
            using (var file = new StreamWriter(new FileStream(tmp, FileMode.CreateNew, FileAccess.Write, FileShare.None)))
                file.Write(text);
            File.Move(tmp, path, true);
        }
        finally { if (File.Exists(tmp)) File.Delete(tmp); }
    }

    private static bool Matches(string path, string expected)
    {
        Check(path);
        return File.Exists(path) && File.ReadAllText(path) == expected;
    }

    internal static bool InitializeDirectory(string dir)
    {
        Check(dir);
        string marker = Path.Combine(dir, "logging-policy-v2.txt");
        string pref = Path.Combine(dir, "logging-enabled.txt");
        if (Matches(marker, "complete")) return Matches(pref, "on");
        Write(pref, "off");
        foreach (string path in Directory.EnumerateFiles(dir, "*", SearchOption.TopDirectoryOnly))
        {
            string leaf = Path.GetFileName(path);
            if (!Names.Contains(leaf) && !PerRun.IsMatch(leaf)) continue;
            if ((File.GetAttributes(path) & FileAttributes.ReparsePoint) != 0) continue;
            Check(path);
            File.Delete(path);
        }
        Write(marker, "complete");
        return false;
    }

    public static bool Initialize() => InitializeDirectory(DirectoryPath());
    public static void Save(bool enabled)
    {
        Initialize();
        Write(Path.Combine(Root, "logging-enabled.txt"), enabled ? "on" : "off");
    }

    public static bool Enabled()
    {
        try
        {
            return Matches(Path.Combine(Root, "logging-policy-v2.txt"), "complete") &&
                Matches(Path.Combine(Root, "logging-enabled.txt"), "on");
        }
        catch (IOException) { return false; }
        catch (UnauthorizedAccessException) { return false; }
    }

    public static void AppendUpdate(string message)
    {
        try
        {
            if (!Enabled()) return;
            string path = Path.Combine(DirectoryPath(), "update.log");
            Check(path);
            File.AppendAllText(path, $"[{DateTimeOffset.Now:O}] {message}{Environment.NewLine}");
        }
        catch (IOException) { }
        catch (UnauthorizedAccessException) { }
    }
}
