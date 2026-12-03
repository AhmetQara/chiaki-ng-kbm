// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL
// Compiled with the actual launcher sources against an isolated registry root.
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Reflection;
using System.Windows.Forms;
using Microsoft.Win32;
using ChiakiMouseLauncher;
using Binding = ChiakiMouseLauncher.Binding;

class KbmLauncherTest
{
    const BindingFlags Hidden = BindingFlags.Instance | BindingFlags.NonPublic;
    static int checks;
    static object Field(MainForm form, string name) { return typeof(MainForm).GetField(name, Hidden).GetValue(form); }
    static object Call(MainForm form, string name, params object[] args) { return typeof(MainForm).GetMethod(name, Hidden).Invoke(form, args); }
    static int Value(MainForm form, string name) { return ((TrackBar)Field(form, name)).Value; }
    static void Check(bool condition, string message) { ++checks; if (!condition) throw new Exception(message); }
    static Binding BindingFor(MainForm form, string name) { return ((List<Binding>)Field(form, "bindings")).Find(delegate(Binding b) { return b.RegName == name; }); }
    static void Assign(MainForm form, string name, Keys key)
    {
        ActionRow row = ((List<ActionRow>)Field(form, "rows")).Find(delegate(ActionRow a) { return a.B.RegName == name; });
        form.BeginCapture(row);
        Call(form, "Assign", key);
    }
    static void CheckLayout(Control control)
    {
        if (control is Label && control.Parent is FlowLayoutPanel)
        {
            Label l = (Label)control;
            if (l.AutoSize && l.MaximumSize.Width > 0)
            {
                Size preferred = l.GetPreferredSize(new Size(l.MaximumSize.Width, 0));
                Check(l.Height >= preferred.Height, "Clipped wrapped label: " + l.Text);
            }
        }
        foreach (Control child in control.Controls) CheckLayout(child);
    }
    [STAThread]
    static int Main(string[] args)
    {
        Application.EnableVisualStyles();
        Application.SetCompatibleTextRenderingDefault(false);
        string reg = args[0];
        try
        {
            foreach (string lang in Strings.Codes)
            {
                Strings.SetLanguage(lang);
                Theme.ForLanguage(lang);
                using (MainForm form = new MainForm())
                {
                    Check(Value(form, "sensitivity") == 300, "Foot default");
                    Check(Value(form, "vehicleSensitivity") == 320, "Vehicle default");
                    Check(Value(form, "aimSensitivity") == 400, "Aim default");
                    Check(Value(form, "deadzone") == 5, "Deadzone default");
                    Check(Value(form, "vehicleThrottle") == 35 && Value(form, "vehicleBrake") == 100, "Pedal defaults");
                    Check(Value(form, "vehicleRampDuration") == 45, "Ramp default");
                    Check((bool)Call(form, "ValidateBindings"), "Default Shift overlap must work");
                    Check(!((Label)Field(form, "holdInfo")).Text.Contains("{0}"), "Formatted hold hint");
                    Check(!((Label)Field(form, "vInfo")).Text.Contains("{0}"), "Formatted mode hint");
                    Assign(form, "left_stick_up", Keys.ShiftKey);
                    Check(BindingFor(form, "left_stick_up").Key == "W" && BindingFor(form, "l3").Key == "Shift", "Rejected conflict must not partially swap");
                    Call(form, "EndCapture");
                    Assign(form, "left_stick_up", Keys.S);
                    Check(BindingFor(form, "left_stick_up").Key == "S" && BindingFor(form, "left_stick_down").Key == "W", "Upstream ordinary swap");
                    Call(form, "ResetDefaults");
                    Assign(form, "drive_hold", Keys.Y);
                    Assign(form, "input_hud", Keys.F7);
                    Check(((Label)Field(form, "holdInfo")).Text.Contains("Y") && ((Label)Field(form, "holdInfo")).Text.Contains("F7"), "Hints use configured keys");
                    ((TrackBar)Field(form, "vehicleRampDuration")).Value = 80;
                    Call(form, "ResetDefaults");
                    Check(((Label)Field(form, "vehicleRampDurationValue")).Text == "4.5 s", "Defaults refresh labels");
                    form.ShowInTaskbar = false;
                    form.StartPosition = FormStartPosition.Manual;
                    form.Location = new Point(-10000, -10000);
                    form.Show();
                    Application.DoEvents();
                    form.PerformLayout();
                    using (Bitmap image = new Bitmap(form.Width, form.Height))
                    {
                        form.DrawToBitmap(image, new Rectangle(0, 0, image.Width, image.Height));
                        CheckLayout(form);
                        if (lang == "en" || lang == "de") {
                            image.Save(Path.Combine(args[1], "launcher-" + lang + ".png"));
                            FlowLayoutPanel options = (FlowLayoutPanel)((Label)Field(form, "holdInfo")).Parent;
                            options.ScrollControlIntoView((Control)Field(form, "vehicleBrake"));
                            Application.DoEvents();
                            form.DrawToBitmap(image, new Rectangle(0, 0, image.Width, image.Height));
                            image.Save(Path.Combine(args[1], "launcher-" + lang + "-vehicle.png"));
                        }
                    }
                }
            }
            using (RegistryKey s = Registry.CurrentUser.CreateSubKey(reg + @"\settings"))
            {
                s.SetValue("mouselauncher_version", "old-version");
                s.SetValue("mouselook_sensitivity", "37.5");
                s.SetValue("mouselook_vehicle_sensitivity", "16.5");
                s.SetValue("mouselook_aim_sensitivity", "39.95");
                s.SetValue("mouselook_deadzone", "0.13");
                s.SetValue("vehicle_auto", "true");
                s.SetValue("vehicle_beep", "true");
                s.SetValue("vehicle_exit_on_aim", "true");
            }
            using (RegistryKey k = Registry.CurrentUser.CreateSubKey(reg + @"\keymap")) k.SetValue("drive_hold", "Y");
            using (MainForm form = new MainForm())
            {
                Check(Value(form, "sensitivity") == 750 && Value(form, "vehicleSensitivity") == 330 && Value(form, "aimSensitivity") == 799, "Legacy settings survive version change");
                Check(Value(form, "deadzone") == 13 && BindingFor(form, "drive_hold").Key == "Y", "Legacy deadzone/key preserved");
                Check((bool)Call(form, "Save"), "Save valid settings");
                using (RegistryKey s = Registry.CurrentUser.OpenSubKey(reg + @"\settings"))
                {
                    Check(Convert.ToString(s.GetValue("mouselook_aim_sensitivity")) == "39.95", "Registry scaling round trip");
                    foreach (string setting in new[] { "vehicle_auto", "vehicle_beep", "vehicle_exit_on_aim" })
                        Check(Convert.ToString(s.GetValue(setting)) == "true", "Preserve hidden setting " + setting);
                }
                ((TrackBar)Field(form, "aimSensitivity")).Value = 800;
                Check((bool)Call(form, "Save"), "Save maximum");
                using (RegistryKey s = Registry.CurrentUser.OpenSubKey(reg + @"\settings")) Check(Convert.ToString(s.GetValue("mouselook_aim_sensitivity")) == "40", "Maximum is 40, not 20");
                BindingFor(form, "drive_hold").Key = "F8";
                Check(!(bool)Call(form, "Save"), "Reserved key must block save/start");
            }
            Console.WriteLine("Launcher integration checks passed: " + checks + "; eight languages; isolated registry.");
            return 0;
        }
        catch (Exception ex) { Console.Error.WriteLine(ex); return 1; }
        finally { Registry.CurrentUser.DeleteSubKeyTree(reg, false); }
    }
}
