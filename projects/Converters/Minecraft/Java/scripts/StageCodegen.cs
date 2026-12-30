#!/usr/bin/env -S dotnet --
#:property PublishAot=false
#:package System.CommandLine@3.0.1
#:package Serilog@4.4.1-dev-02443
#:package Serilog.Sinks.Console@6.1.1

using System.CommandLine;
using System.Runtime.InteropServices;
using System.Text;
using System.Text.Json;
using System.Text.Json.Nodes;
using System.Text.Json.Schema;
using System.Text.Json.Serialization;
using System.Text.RegularExpressions;
using Serilog;

namespace Lodestone.Scripts;

//TODO if I already codegen everything surely I can nuke the macros and exclusively use this...

public enum VersionType
{
    Release,
    Snapshot,
    PreRelease,
    ReleaseCandidate,
    CombatTest,
    Experimental
}

public readonly record struct Version(
    [property: JsonPropertyName("display_name")] string? DisplayName = null,
    [property: JsonPropertyName("type")] VersionType Type = VersionType.Release,
    [property: JsonPropertyName("data_version")]
    int? DataVersion = null,
    [property: JsonPropertyName("save_format_version")]
    int? SaveFormatVersion = null,
    [property: JsonPropertyName("data_pack_version")]
    float? DataPackVersion = null,
    [property: JsonPropertyName("aliases")]
    List<string>? Aliases = null)
{
    public string AsStructFields(string name)//todo this can be done better
    {
        List<string> fields = [];
        List<string>? aliases = Aliases?.Where(a => !string.IsNullOrWhiteSpace(a)).Select(a => $"\"{a}\"").ToList();
        
        fields.Add($".id = \"{name}\"");
        if (!string.IsNullOrWhiteSpace(DisplayName)) fields.Add($".displayName = \"{DisplayName}\"");
        if (DataVersion.HasValue) fields.Add($".dataVersion = {DataVersion.Value}");
        if (SaveFormatVersion.HasValue) fields.Add($".saveFormatVersion = {SaveFormatVersion.Value}");
        if (DataPackVersion.HasValue) fields.Add($".dataPackVersion = {DataPackVersion.Value}");
        if (aliases is { Count: > 0 }) fields.Add($".aliases = {{ {string.Join(", ", aliases)} }}");

        return string.Join(", ", fields);
    }
}

public readonly record struct Stage(
    [property: JsonPropertyName("name")] string Name,
    [property: JsonPropertyName("versions")]
    OrderedDictionary<string, Version> Versions);

internal static partial class Program
{
    private static readonly JsonSerializerOptions Options = new()
    {
        ReadCommentHandling = JsonCommentHandling.Skip,
        AllowTrailingCommas = true,
        PropertyNamingPolicy = JsonNamingPolicy.SnakeCaseLower,
        Converters = { new JsonStringEnumConverter(JsonNamingPolicy.SnakeCaseLower) },
        IndentSize = 2,
        WriteIndented = true
    };
    private static readonly string[] MetaExtensions = [".json", ".jsonc"];

    [GeneratedRegex(@"^\d+[-_]")]
    private static partial Regex PrefixRegex();

    public static async Task<int> Main(string[] args)
    {
        Log.Logger = new LoggerConfiguration().WriteTo
                                              .Console(outputTemplate:
                                                       "{Timestamp:HH:mm:ss} [{Level:u3} | {SourceContext}] {Message:lj}{NewLine}{Exception}")
                                              .CreateLogger()
                                              .ForContext("SourceContext", Path.GetFileName(Environment.ProcessPath));

        //shitty rules cuz im half asleep and want to go to sleep now
        SymbolFormatter.Instance.Register(VersionType.Snapshot, (s, _, _) => $"snap{s}");
        SymbolFormatter.Instance.Register(VersionType.Release, (s, _, _) => $"r{s.TrimStart('_')}", (_, stage) => stage.Key is "release" or "flattened" or "gamma");
        SymbolFormatter.Instance.Register(VersionType.PreRelease, (s, _, _) => $"r{s.TrimStart('_')}", (_, stage) => stage.Key is "release" or "flattened" or "gamma");
        SymbolFormatter.Instance.Register(VersionType.ReleaseCandidate, (s, _, _) => $"r{s.TrimStart('_')}", (_, stage) => stage.Key is "release" or "flattened" or "gamma");
        SymbolFormatter.Instance.Register(VersionType.Experimental, (s, _, _) => $"r{s.TrimStart('_')}", (_, stage) => stage.Key is "release" or "flattened" or "gamma");
        SymbolFormatter.Instance.Register(VersionType.Release,
          (s, _, _) => s.StartsWith("in_", StringComparison.Ordinal) ? s.Remove(2, 1) : s,
          (_, stage) => stage.Key.Equals("indev", StringComparison.OrdinalIgnoreCase)
        );
        SymbolFormatter.Instance.Register(VersionType.Release,
          (s, _, _) => s.StartsWith("inf_", StringComparison.Ordinal) ? s.Remove(3, 1) : s,
          (_, stage) => stage.Key.Equals("infdev", StringComparison.OrdinalIgnoreCase)
        );
        SymbolFormatter.Instance.Register(VersionType.Release,
          (s, _, _) => s.StartsWith("rd_", StringComparison.Ordinal) ? s.Remove(2, 1) : s,
          (_, stage) => stage.Key.Equals("pre_classic", StringComparison.OrdinalIgnoreCase)
        );

        var inputOption = new Argument<DirectoryInfo>("directory")
        {
            Description = "The root directory containing all the stage metas",
        }.AcceptExistingOnly();

        var outputOption = new Option<DirectoryInfo>("--output", "-o")
        {
            Description = "The output directory",
            Required = true
        }.AcceptExistingOnly();

        RootCommand rootCommand = new("libLodestone stage codegen")
        {
            inputOption,
            outputOption
        };

        rootCommand.SetAction(async res =>
        {
            DirectoryInfo i = res.GetValue(inputOption)!;
            DirectoryInfo o = res.GetValue(outputOption)!;

            OrderedDictionary<string, Stage> stages = [];

            //I really should publish shiki to nuget
            //I could just import storage from that
            var files = i.EnumerateFiles()
                             .Where(f => !f.Name.StartsWith('.') && MetaExtensions.Contains(f.Extension, StringComparer.OrdinalIgnoreCase))
                             .OrderBy(f => f.Name, StringComparer.OrdinalIgnoreCase);
            foreach (FileInfo f in files)
            {
                try
                {
                    Match match = PrefixRegex().Match(f.Name);
                    string id = match.Success && match.Length < f.Name.Length
                                    ? f.Name[match.Length..]
                                    : f.Name;

                    id = Path.GetFileNameWithoutExtension(id);

                    await using FileStream file = f.OpenRead();
                    Stage stage = await JsonSerializer.DeserializeAsync<Stage>(file, Options);

                    stages.Add(id, stage);
                }
                catch (Exception e)
                {
                    Log.Error(e, "Failed to deserialize '{Path}'", f);
                }
            }

            FileInfo sf = new(Path.Combine(i.FullName, ".stage.schema.json"));
            JsonNode sc = Options.GetJsonSchemaAsNode(typeof(Stage));
            await File.WriteAllTextAsync(sf.FullName, sc.ToJsonString(Options));

            StageGenerator stageGenerator = new();
            await stageGenerator.WriteAsync(o.FullName, stages);

            VersionGenerator versionGenerator = new();
            await versionGenerator.WriteAsync(o.FullName, stages);
        });

        return await rootCommand.Parse(args).InvokeAsync();
    }
}

internal interface IGenerator<in T>
{
    string FileName { get; }

    Task WriteAsync(string directory, IReadOnlyCollection<T> values);

    Task<string> GenerateAsync(IReadOnlyCollection<T> values);
}

internal abstract class Generator<T> : IGenerator<T>
{
    public abstract string FileName { get; }

    public async Task WriteAsync(string directory, IReadOnlyCollection<T> values)
    {
        string path = Path.Combine(directory, FileName);

        await using FileStream fs = new(path, FileMode.Create, FileAccess.Write, FileShare.None, bufferSize: 4096, useAsync: true);
        await using StreamWriter writer = new(fs, Encoding.UTF8);

        await writer.WriteAsync(await GenerateAsync(values));
    }

    public abstract Task<string> GenerateAsync(IReadOnlyCollection<T> values);
}

internal class StageGenerator : Generator<KeyValuePair<string, Stage>>
{
    public override string FileName => "Stage.Definitions.g.inl";

    public override async Task<string> GenerateAsync(IReadOnlyCollection<KeyValuePair<string, Stage>> values)
    {
        List<string> vals = [.. await Task.WhenAll(values.Select(GenerateMacroAsync))];

        return $"""
                /** AUTO GENERATED, DO NOT EDIT THIS FILE.
                * 
                * @file {FileName}
                * @generator {Path.GetFileName(AppContext.GetData("EntryPointFilePath") as string)}
                * @date {DateTime.Now.ToShortDateString()}
                */

                #ifndef LODESTONE_VERSION_STAGES_H
                #define LODESTONE_VERSION_STAGES_H

                #define LODESTONE_STAGES(X) \
                    {string.Join(" \\\n    ", vals)}

                #endif // LODESTONE_VERSION_STAGES_H

                """;
    }

    private static Task<string> GenerateMacroAsync(KeyValuePair<string, Stage> val) =>
        Task.FromResult($"X({val.Key}, \"{val.Value.Name}\")");
}

internal class VersionGenerator : Generator<KeyValuePair<string, Stage>>
{
    public override string FileName => "Version.Definitions.g.inl";

    public override async Task<string> GenerateAsync(IReadOnlyCollection<KeyValuePair<string, Stage>> values)
    {
        List<string> vals = [.. await Task.WhenAll(values.Select(GenerateMacroAsync))];

        return $"""
                /** AUTO GENERATED, DO NOT EDIT THIS FILE.
                * 
                * @file {FileName}
                * @generator {Path.GetFileName(AppContext.GetData("EntryPointFilePath") as string)}
                * @date {DateTime.Now.ToShortDateString()}
                */

                #ifndef LODESTONE_VERSION_VERSIONS_H
                #define LODESTONE_VERSION_VERSIONS_H

                {string.Join("\n\n", vals)}

                #endif // LODESTONE_VERSION_VERSIONS_H
                """;
    }

    private static async Task<string> GenerateMacroAsync(KeyValuePair<string, Stage> stage) =>
        $"""
         #define LODESTONE_STAGE_{SymbolFormatter.Sanitize(stage.Key).ToUpperInvariant()}(X) \
             {string.Join(" \\\n    ", await Task.WhenAll(stage.Value.Versions.Select(x => GenerateXMacroAsync(x, stage))))}
         """;

    private static Task<string> GenerateXMacroAsync(KeyValuePair<string, Version> val, KeyValuePair<string, Stage> stage)
    {
        string sym = SymbolFormatter.Instance.Format(val, stage);
        
        string f = val.Value.AsStructFields(val.Key);
        return Task.FromResult(string.IsNullOrWhiteSpace(f) ? $"X({sym})" : $"X({sym}, {f})");
    }
}

public class SymbolFormatter
{
    public static SymbolFormatter Instance { get; } = new();

    private SymbolFormatter() {}
    
    //todo switch away from valuetuple into own struct im too sleepy rn
    private readonly Dictionary<VersionType, List<(Func<string, KeyValuePair<string, Version>, KeyValuePair<string, Stage>, string> Rule, Func<KeyValuePair<string, Version>, KeyValuePair<string, Stage>, bool> Predicate)>> _rules = [];

    public void Register(VersionType version,
                         Func<string, KeyValuePair<string, Version>, KeyValuePair<string, Stage>, string> rule,
                         Func<KeyValuePair<string, Version>, KeyValuePair<string, Stage>, bool> predicate)
    {
        ref var rules = ref CollectionsMarshal.GetValueRefOrAddDefault(_rules, version, out _);
        rules ??= [];
        
        rules.Add((rule, predicate));
    }

#pragma warning disable CA1822
    //IT DOES ACCESS INSTANCE DATA WTF ARE YOU ON RESHARPER
    //IT LITERALLY CALLS THROUGH THISPTR TO GET TO OTHER REGISTER
    public void Register(VersionType version, Func<string, KeyValuePair<string, Version>, KeyValuePair<string, Stage>, string> rule) => Register(version, rule, (_, _) => true);
#pragma warning restore CA1822
    
    public string Format(KeyValuePair<string, Version> version, KeyValuePair<string, Stage> stage)
    {
        // if (!string.IsNullOrEmpty(version.Value.DisplayName))
        //     return version.Value.DisplayName;
        
        string sym = Sanitize(version.Key);
        if (!_rules.TryGetValue(version.Value.Type, out var rules)) return sym;
        
        foreach (var (rule, predicate) in rules)
        {
            if (predicate(version, stage))
            {
                return rule(sym, version, stage);
            }
        }

        return sym;
    }

    public static string Sanitize(string s)
    {
        if (string.IsNullOrWhiteSpace(s))
            return "_";

        var b = s.Length <= 256 ? stackalloc char[s.Length] : new char[s.Length];
        
        bool u = false;
        int i = 0;
        foreach (char c in s)
        {
            if (char.IsAsciiLetterOrDigit(c))
            {
                b[i++] = c;
                u = false;
            }
            else if (!u)
            {
                b[i++] = '_';
                u = true;
            }
        }

        if (i > 1 && b[i - 1] == '_')
            i--;

        string res = new(b[..i]);
        return char.IsAsciiDigit(res[0]) ? "_" + res : res;
    }
}