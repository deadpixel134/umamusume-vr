using System.Diagnostics;
using UmaVR.Management;

namespace UmaVR.Configurator;

internal sealed partial class MainForm
{
    private readonly CheckBox _saveLogs = TaggedCheckBox("LogEnabled");
    private readonly TabPage _logsTab = new() { Tag = "TabLogs", AutoScroll = true };

    private void BuildLogsTab()
    {
        var grid = Grid();
        AddRow(grid, "LogSaving", _saveLogs);
        AddRow(grid, "LogManage", TaggedButton("LogOpen", () => Run("StatusReady", () =>
        {
            string path = LogPolicy.DirectoryPath();
            using var process = Process.Start(new ProcessStartInfo(path) { UseShellExecute = true });
        })));
        AddRow(grid, "LogPolicy", new Label { Tag = "LogPolicyHint", AutoSize = true, MaximumSize = new Size(460, 0) });
        _logsTab.Controls.Add(grid);
    }
}
