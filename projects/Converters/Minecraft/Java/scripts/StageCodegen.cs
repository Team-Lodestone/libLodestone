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
    [property: JsonPropertyName("display_name")]
    string? DisplayName = null,
    [property: JsonPropertyName("type")] VersionType Type = VersionType.Release,
    [property: JsonPropertyName("data_version")]
    int? DataVersion = null,
    [property: JsonPropertyName("save_format_version")]
    int? SaveFormatVersion = null,
    [property: JsonPropertyName("data_pack_version")]
    float? DataPackVersion = null,
    [property: JsonPropertyName("aliases")]
    List<string>? Aliases = null);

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
        SymbolFormatter.Instance.Register(VersionType.Release, (s, _, _) => $"r{s.TrimStart('_')}",
                                          (_, stage) => stage.Key is "release" or "flattened" or "gamma");
        SymbolFormatter.Instance.Register(VersionType.PreRelease, (s, _, _) => $"r{s.TrimStart('_')}",
                                          (_, stage) => stage.Key is "release" or "flattened" or "gamma");
        SymbolFormatter.Instance.Register(VersionType.ReleaseCandidate, (s, _, _) => $"r{s.TrimStart('_')}",
                                          (_, stage) => stage.Key is "release" or "flattened" or "gamma");
        SymbolFormatter.Instance.Register(VersionType.Experimental, (s, _, _) => $"r{s.TrimStart('_')}",
                                          (_, stage) => stage.Key is "release" or "flattened" or "gamma");
        SymbolFormatter.Instance.Register(VersionType.Release,
                                          (s, _, _) =>
                                              s.StartsWith("in_", StringComparison.Ordinal) ? s.Remove(2, 1) : s,
                                          (_, stage) => stage.Key.Equals("indev", StringComparison.OrdinalIgnoreCase)
                                         );
        SymbolFormatter.Instance.Register(VersionType.Release,
                                          (s, _, _) =>
                                              s.StartsWith("inf_", StringComparison.Ordinal) ? s.Remove(3, 1) : s,
                                          (_, stage) => stage.Key.Equals("infdev", StringComparison.OrdinalIgnoreCase)
                                         );
        SymbolFormatter.Instance.Register(VersionType.Release,
                                          (s, _, _) =>
                                              s.StartsWith("rd_", StringComparison.Ordinal) ? s.Remove(2, 1) : s,
                                          (_, stage) =>
                                              stage.Key.Equals("pre_classic", StringComparison.OrdinalIgnoreCase)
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
                         .Where(f => !f.Name.StartsWith('.') &&
                                     MetaExtensions.Contains(f.Extension, StringComparer.OrdinalIgnoreCase))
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

            HeaderGenerator<KeyValuePair<string, Stage>> historyHeaderGenerator = new("History.g.h");
            historyHeaderGenerator.Register(HeaderGenerator.INCLUDE_HEADERS_IDX, new HeaderGenerator.IncludeGenerator([ "Lodestone.Minecraft.Java/versioning/Stage.h", "Lodestone.Minecraft.Java/versioning/Version.h", "string_view", "Lodestone.Common/util/Math.h" ]));
            historyHeaderGenerator.Register(HeaderGenerator.FILE_CONTENT_IDX, new StageDeclarationsGenerator());
            historyHeaderGenerator.Register(HeaderGenerator.FILE_CONTENT_IDX, new VersionsGenerator());
            historyHeaderGenerator.Register(HeaderGenerator.FILE_CONTENT_IDX, new StageImplementationsGenerator());

            await historyHeaderGenerator.WriteAsync(o.FullName, stages);
            
            Log.Information("Done!");
        });

        return await rootCommand.Parse(args).InvokeAsync();
    }
}

internal interface IGenerator
{
    Task<string> GenerateAsync();
}

internal interface IGenerator<in T>
{
    Task<string> GenerateAsync(IReadOnlyCollection<T> values);
}

internal union Generator<T>(IGenerator, IGenerator<T>);

internal interface IFileGenerator<in T>
{
    string FileName { get; }

    Task WriteAsync(string directory, IReadOnlyCollection<T> values);

    Task<string> GenerateAsync(IReadOnlyCollection<T> values);

    Task<IReadOnlyCollection<string>> GetTemplate();
}

internal abstract class FileGenerator<T> : IFileGenerator<T>
{
    public abstract string FileName { get; }
    private readonly OrderedDictionary<int, List<Generator<T>>> _generators = [];

    public void Register(int idx, Generator<T> generator)
    {
        if (!_generators.TryGetValue(idx, out var generators))
        {
            generators = [];
            _generators.Add(idx, generators);
        }

        generators.Add(generator);
    }

    public async Task WriteAsync(string directory, IReadOnlyCollection<T> values)
    {
        string path = Path.Combine(directory, FileName);

        await using FileStream fs = new(path, FileMode.Create, FileAccess.Write, FileShare.None, bufferSize: 4096,
                                        useAsync: true);
        await using StreamWriter writer = new(fs, Encoding.UTF8);

        await writer.WriteAsync(await GenerateAsync(values));
    }

    public virtual async Task<string> GenerateAsync(IReadOnlyCollection<T> values)
    {
        StringBuilder bs = new();
        var template = await GetTemplate();

        foreach ((int idx, string t) in template.Index())
        {
            if (_generators.TryGetValue(idx, out var generators))
            {
                List<string> vals = [.. await Task.WhenAll(generators.Select(x => x switch
                {
                    IGenerator g => g.GenerateAsync(),
                    IGenerator<T> tg => tg.GenerateAsync(values)
                }))];
                
                bs.Append(string.Join(Environment.NewLine, vals));
            }

            bs.Append(t);
        }

        return bs.ToString();
    }

    public abstract Task<IReadOnlyCollection<string>> GetTemplate();
}

internal class HeaderGenerator
{
    public const int INCLUDE_HEADERS_IDX = 1;
    public const int FILE_CONTENT_IDX = 2;
    
    public class IncludeGenerator(IEnumerable<string> headers) : IGenerator
    {
        public Task<string> GenerateAsync() => Task.FromResult(string.Join(Environment.NewLine, headers.Select(x => $"#include <{x}>")));
    }
}

partial class HeaderGenerator<T>(string filename) : FileGenerator<T>
{
    public override string FileName => filename;

    public override Task<IReadOnlyCollection<string>> GetTemplate()
    {
        string header = HeaderCharRegex.Replace(FileName.ToUpperInvariant(), "_").Trim('_');
        return Task.FromResult<IReadOnlyCollection<string>>([
            $"""
             /** AUTO GENERATED, DO NOT EDIT THIS FILE.
              * 
              * @file {FileName}
              * @generator {Path.GetFileName(AppContext.GetData("EntryPointFilePath") as string)}
              * @date {DateTime.Now.ToShortDateString()}
              */

             #ifndef {header}
             #define {header}
              
             """,
            Environment.NewLine,
            $"""

             #endif // {header}
             """
        ]);
    }

    [GeneratedRegex(@"[^A-Z0-9]+")] private static partial Regex HeaderCharRegex { get; }
}

internal class StageDeclarationsGenerator : IGenerator<KeyValuePair<string, Stage>>
{
    public async Task<string> GenerateAsync(IReadOnlyCollection<KeyValuePair<string, Stage>> values)
    {
        List<string> indexes = [.. await Task.WhenAll(values.Select(GenerateIndex))];
        List<string> decls = [.. await Task.WhenAll(values.Select(GenerateDeclaration))];

        return $$"""
                 namespace lodestone::minecraft::java::stages {
                     enum class Index : std::uint32_t {
                         {{string.Join(",\n        ", indexes)}},
                         Count
                     };
                     
                     {{string.Join("\n    ", decls)}}
                 }

                 """;
    }

    private static Task<string> GenerateIndex(KeyValuePair<string, Stage> val) => Task.FromResult(val.Key);

    private static Task<string> GenerateDeclaration(KeyValuePair<string, Stage> val) =>
        Task.FromResult($"extern inline const Stage {val.Key};");
}

internal class StageImplementationsGenerator : IGenerator<KeyValuePair<string, Stage>>
{
    public async Task<string> GenerateAsync(IReadOnlyCollection<KeyValuePair<string, Stage>> values)
    {
        List<string> impls = [.. await Task.WhenAll(values.Select(GenerateImplementation))];
        List<string> refs = [.. await Task.WhenAll(values.Select(GenerateReference))];

        return $$"""
                 namespace lodestone::minecraft::java::stages {
                     {{string.Join("\n    ", impls)}}

                     inline constexpr std::array<const Stage*, {{values.Count}}> all {
                        {{string.Join(",\n       ", refs)}}
                     };
                 }
                 """;
    }

    private static Task<string> GenerateImplementation(KeyValuePair<string, Stage> val) => Task.FromResult(
     $$"""
       inline constexpr Stage {{val.Key}} {
           .ordinal = static_cast<std::uint32_t>(Index::{{val.Key}}) + 1,
           .name = "{{val.Value.Name}}",
           .versions = versions::{{val.Key}}::all,
       };
       """);
    
    private static Task<string> GenerateReference(KeyValuePair<string, Stage> val) => Task.FromResult($"&{val.Key}");
}

internal class VersionsGenerator : IGenerator<KeyValuePair<string, Stage>>
{
    private static readonly ILogger Logger = Log.ForContext<VersionsGenerator>();
    
    public async Task<string> GenerateAsync(IReadOnlyCollection<KeyValuePair<string, Stage>> values)
    {
        Logger.Verbose("Generating versions for {Count} stages...", values.Count);
        
        List<string> impls = [.. await Task.WhenAll(values.Select(GenerateImplementation))];
        List<string> lookups = [.. await Task.WhenAll(values.Select(GenerateLookup))];

        return $$"""
                 namespace lodestone::minecraft::java::versions {
                     {{string.Join("\n", impls)}}
                     
                     /** Resolves a version by its ID
                      *
                      * <auto-generated />
                      */
                     constexpr const Version *byId(const std::string_view &key) {
                        switch (::lodestone::common::util::math::fnv1a64(key)) {
                            {{string.Join("\n", lookups)}}
                            default: return nullptr;
                        };
                        
                        return nullptr;
                     };
                 }
                 """;
    }

    private static async Task<string> GenerateImplementation(KeyValuePair<string, Stage> val)
    {
        Logger.Information("Generating versions implementation for stage {Key}...", val.Key);
        
        IEnumerable<string> indexes = await Task.WhenAll(val.Value.Versions.Select(x => GenerateIndex(val, x)));
        IEnumerable<string> details = (await Task.WhenAll(val.Value.Versions.Select(x => GenerateDetail(val, x)))).Where(x => !string.IsNullOrWhiteSpace(x));
        IEnumerable<string> impls = await Task.WhenAll(val.Value.Versions.Select(x => GenerateImplementation(val, x)));
        IEnumerable<string> decls = await Task.WhenAll(val.Value.Versions.Select(x => GenerateDeclaration(val, x)));
        
        return
            $$$"""
               namespace {{{val.Key}}} {
                    inline constexpr const Stage *stage = &stages::{{{val.Key}}};
               
                    enum class Index : std::uint32_t {
                        {{{string.Join(",\n", indexes)}}},
                        Count
                    };
                    
                    namespace detail {
                         {{{string.Join("\n", details)}}}
                    }
                    
                    inline constexpr std::array<Version, static_cast<std::size_t>(Index::Count)> all {{
                        {{{string.Join(",\n", impls)}}}
                    }};
                    
                    {{{string.Join("\n", decls)}}}
               } // namespace {{{val.Key}}}
               """;
    }

    private static Task<string> GenerateIndex(KeyValuePair<string, Stage> stage, KeyValuePair<string, Version> ver) => Task.FromResult(SymbolFormatter.Instance.Format(ver, stage));
    private static Task<string> GenerateDetail(KeyValuePair<string, Stage> stage, KeyValuePair<string, Version> ver)
    {
        if (ver.Value.Aliases is not { Count: > 0 })
        {
            return Task.FromResult(string.Empty);
        }

        Logger.Verbose("Generating detail namespace for version {Id}", ver.Key);
        
        string sym = SymbolFormatter.Instance.Format(ver, stage);
        return Task.FromResult($$"""
                                 namespace {{sym}} {
                                     inline constexpr std::array<std::string_view, {{ver.Value.Aliases.Count}}> aliases {
                                         {{string.Join(",\n", ver.Value.Aliases.Select(a => $"\"{a}\""))}}
                                     };
                                 } // namespace {{sym}}
                                 """);
    }
    
    private static async Task<string> GenerateLookup(KeyValuePair<string, Stage> stage)
    {
        IEnumerable<string> cases = await Task.WhenAll(stage.Value.Versions.Select(x => GenerateLookupCase(stage, x)));

        return string.Join("\n", cases);
    }

    
    private static Task<string> GenerateLookupCase(KeyValuePair<string, Stage> stage, KeyValuePair<string, Version> ver)
    {
        Logger.Verbose("Generating lookup case for version {Id}", ver.Key);
        List<string> keys = [ver.Key];
        
        if (ver.Value.Aliases != null)
        {
            keys.AddRange(ver.Value.Aliases.Where(x => !string.IsNullOrWhiteSpace(x)));
        }
        
        StringBuilder cases = new();
        foreach (string key in keys)
        {
            cases.AppendLine($"case \"{key}\"_hash: ");
        }
        
        string sym = SymbolFormatter.Instance.Format(ver, stage);
        return Task.FromResult($$"""
                                 {{cases}}
                                    return &{{stage.Key}}::{{sym}};
                                 """);
    }

    private static Task<string> GenerateImplementation(KeyValuePair<string, Stage> stage, KeyValuePair<string, Version> ver)
    {
        Version version = ver.Value;
        Logger.Verbose("Generating struct impl for version {Id}", ver.Key);
        
        List<string> fields = [];

        string sym = SymbolFormatter.Instance.Format(ver, stage);

        fields.Add($".ordinal = static_cast<std::uint32_t>(Index::{sym}) + 1");
        fields.Add(".stage = stage");
        fields.Add($".id = \"{ver.Key}\"");
        if (!string.IsNullOrWhiteSpace(version.DisplayName)) fields.Add($".displayName = \"{version.DisplayName}\"");
        if (version.DataVersion.HasValue) fields.Add($".dataVersion = {version.DataVersion.Value}");
        if (version.SaveFormatVersion.HasValue) fields.Add($".saveFormatVersion = {version.SaveFormatVersion.Value}");
        if (version.DataPackVersion.HasValue) fields.Add($".dataPackVersion = {version.DataPackVersion.Value}");
        if (version.Aliases is { Count: > 0 }) fields.Add($".aliases = detail::{sym}::aliases");
        
        return Task.FromResult($$"""
                                 {
                                    {{string.Join(",\n", fields)}}
                                 }
                                 """);
    }

    private static Task<string> GenerateDeclaration(KeyValuePair<string, Stage> stage,
                                                    KeyValuePair<string, Version> ver)
    {
        string sym = SymbolFormatter.Instance.Format(ver, stage);
        
        return
            Task.FromResult($"inline constexpr const Version &{sym} = all[static_cast<std::size_t>(Index::{sym})];");
    }
}

public class SymbolFormatter
{
    public static SymbolFormatter Instance { get; } = new();

    private SymbolFormatter()
    {
    }

    //todo switch away from valuetuple into own struct im too sleepy rn
    private readonly
        Dictionary<VersionType, List<(Func<string, KeyValuePair<string, Version>, KeyValuePair<string, Stage>, string>
            Rule, Func<KeyValuePair<string, Version>, KeyValuePair<string, Stage>, bool> Predicate)>> _rules = [];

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
    public void Register(VersionType version,
                         Func<string, KeyValuePair<string, Version>, KeyValuePair<string, Stage>, string> rule) =>
        Register(version, rule, (_, _) => true);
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