#include <QCommandLineParser>
#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QSettings>
#include <QStandardPaths>
#include <QTemporaryFile>
#include <QTimer>
#include <QUrl>
#include <logfault/logfault.h>

#include <fstream>
#include <iostream>
#include <optional>

using logfault::LogLevel;

static std::optional<LogLevel> parseLevel(const QString &name)
{
    if (name == "off") return LogLevel::DISABLED;
    if (name == "error") return LogLevel::ERROR;
    if (name == "warn") return LogLevel::WARN;
    if (name == "info") return LogLevel::INFO;
    if (name == "debug") return LogLevel::DEBUGGING;
    if (name == "trace") return LogLevel::TRACE;
    return std::nullopt;
}

static int fail(const QString &message)
{
    std::cerr << "desktop-example: " << message.toStdString() << '\n';
    return 2;
}

int main(int argc, char **argv)
{
    QCoreApplication::setOrganizationName("Example");
    QCoreApplication::setApplicationName("DesktopExample");
    QCoreApplication::setApplicationVersion("1.0");

    QCommandLineParser cli;
    cli.setApplicationDescription("Qt Quick desktop example");
    const auto help = cli.addHelpOption();
    const auto version = cli.addVersionOption();
    const QCommandLineOption profile({"p", "profile"}, "Use an isolated profile.", "directory");
    const QCommandLineOption logFile("log-file", "Enable the file sink and override its path.", "path");
    const QCommandLineOption logLevel("log-level",
        "Override the file threshold (error, warn, info, debug, trace).", "level");
    const QCommandLineOption smoke("smoke-test", "Load the UI and exit without user interaction.");
    cli.addOptions({profile, logFile, logLevel, smoke});

    QStringList arguments;
    for (int i = 0; i < argc; ++i)
        arguments.append(QString::fromLocal8Bit(argv[i]));
    if (!cli.parse(arguments))
        return fail(cli.errorText());
    if (cli.isSet(help)) {
        std::cout << cli.helpText().toStdString();
        return 0;
    }
    if (cli.isSet(version)) {
        std::cout << "DesktopExample 1.0\n";
        return 0;
    }
    if (!cli.positionalArguments().isEmpty())
        return fail("Unexpected positional arguments.");
    for (const auto &option : {profile, logFile, logLevel}) {
        if (cli.values(option).size() > 1 || (cli.isSet(option) && cli.value(option).trimmed().isEmpty()))
            return fail("Expected one nonempty value for --" + option.names().constLast());
    }
    if (cli.isSet(profile) && cli.value(profile).startsWith('-'))
        return fail("Use a profile directory path, such as ./-example.");
    if (cli.isSet(logFile) && cli.value(logFile).startsWith('-'))
        return fail("Use a log path, such as ./-example.log.");
    const auto levelOverride = parseLevel(cli.value(logLevel));
    if (cli.isSet(logLevel) && (!levelOverride || *levelOverride == LogLevel::DISABLED))
        return fail("Invalid --log-level. Use error, warn, info, debug, or trace.");

    const bool isolated = cli.isSet(profile);
    const QDir root(isolated ? QDir(cli.value(profile)).absolutePath() : QString());
    const QString profileCache = isolated ? root.filePath("cache") : QString();
    if (isolated)
        qputenv("XDG_CACHE_HOME", QFile::encodeName(profileCache));

    // Pass only the program name to Qt. This example exposes its own CLI.
    int qtArgc = 1;
    char *qtArgv[] = {argv[0], nullptr};
    QGuiApplication app(qtArgc, qtArgv);
    QQuickStyle::setStyle("Fusion");

    const QString config = isolated ? root.filePath("config")
        : QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    const QString data = isolated ? root.filePath("data")
        : QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    const QString logs = QDir(data).filePath("logs");

    QStringList directories{config, data, logs};
    if (isolated)
        directories.append(profileCache);
    for (const auto &directory : directories) {
        if (directory.isEmpty() || !QDir().mkpath(directory))
            return fail("Cannot create " + directory);
        QTemporaryFile probe(QDir(directory).filePath(".write-check-XXXXXX"));
        if (!probe.open())
            return fail("Cannot write to " + directory + ": " + probe.errorString());
    }

    QSettings settings(QDir(config).filePath("preferences.ini"), QSettings::IniFormat);
    settings.setFallbacksEnabled(false);
    const auto consoleLevel = parseLevel(settings.value("logging/consoleLevel", "info").toString())
                                  .value_or(LogLevel::INFO);
    const auto savedFileLevel = parseLevel(settings.value("logging/fileLevel", "off").toString())
                                    .value_or(LogLevel::DISABLED);
    const QString path = cli.isSet(logFile) ? cli.value(logFile)
        : settings.value("logging/filePath", "run.log").toString();
    const auto threshold = levelOverride.value_or(
        savedFileLevel == LogLevel::DISABLED ? LogLevel::INFO : savedFileLevel);

    // Streams outlive the logfault handlers that reference them.
    static std::ofstream output;
    auto &logger = logfault::LogManager::Instance();
    if (consoleLevel != LogLevel::DISABLED)
        logger.AddHandler(std::make_unique<logfault::StreamHandler>(std::clog, consoleLevel));
    if (cli.isSet(logFile) || savedFileLevel != LogLevel::DISABLED) {
        const QString destination = QDir(logs).absoluteFilePath(path);
        output.open(QFile::encodeName(destination).constData(), std::ios::app);
        if (!output)
            return fail("Cannot open log file " + destination);
        logger.AddHandler(std::make_unique<logfault::StreamHandler>(output, threshold));
    }
    LFLOG_INFO << "Desktop example started";
    LFLOG_DEBUG << "Debug logging enabled";

    QQmlApplicationEngine engine;
    engine.setInitialProperties({{"preferencesUrl", QUrl::fromLocalFile(settings.fileName())}});
    engine.loadFromModule("Example.Desktop", "Main");
    if (engine.rootObjects().isEmpty())
        return fail("Cannot load the QML window.");
    if (cli.isSet(smoke))
        QTimer::singleShot(0, &app, &QCoreApplication::quit);
    return app.exec();
}
