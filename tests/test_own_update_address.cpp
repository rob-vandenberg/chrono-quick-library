// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono Quick library: the tests of the updates from an address of a program's own.
// Copyright (C) 2026 Rob Vandenberg <RobVandenberg64@gmail.com>
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU Affero General Public License version 3 as
// published by the Free Software Foundation.
//
// This program is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero
// General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.


#include "chrono_quick/program/c_program.h"
#include "chrono_quick/updates/c_updater.h"
#include "update_certificates.h"
#include "web_server.h"

#include <QCryptographicHash>
#include <QFile>
#include <QGuiApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSettings>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>
#include <QtQml/QQmlExtensionPlugin>

// --- Version ------------------------------------------------------------
// test_own_update_address.cpp 0.0.30

// --- Version history ----------------------------------------------------
// v0.0.30: Initial release

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)

using namespace chrono_quick;
using InstallKind = CUpdater::InstallKind;
using State = CUpdater::State;

// A server of the test's own, on this computer, is the home server. Nothing leaves the computer and nothing is installed.
class TestOwnUpdateAddress : public QObject
{
    Q_OBJECT

private:
    static QByteArray list(const QUrl& file, const QByteArray& contents, const QString& page = {}, const QByteArray& counted = {})
    {
        const QByteArray sum = QCryptographicHash::hash(counted.isEmpty() ? contents : counted, QCryptographicHash::Sha256).toHex();
        const QJsonObject asset{{"name", "chrono-example-2.0.0-amd64.deb"}, {"browser_download_url", file.toString()},
                                {"size", contents.size()}, {"digest", QString::fromLatin1("sha256:" + sum)}};
        QJsonObject release{{"tag_name", "2.0.0"}, {"assets", QJsonArray{asset}}};
        if (!page.isEmpty())
            release.insert("html_url", page);
        return QJsonDocument(QJsonArray{release}).toJson();
    }
    static void sendOn(QTcpSocket* socket, const QUrl& to)
    {
        WebServer::send(socket, WebServer::page("It is over there", "Location: " + to.toEncoded() + "\r\n", "302 Found"));
    }
    QString certificateFile(const QByteArray& certificate)
    {
        const QString path = m_folder.filePath("certificate.pem");
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly) || file.write(certificate) != certificate.size())
            return {};
        return path;
    }
    CUpdater::Program program(const QUrl& address, const QByteArray& certificate = kCertificateOfTheServer)
    {
        return {.name = "Chrono Example", .repository = {}, .version = "1.0.0", .address = address.toString(),
                .certificate = certificate.isEmpty() ? QString() : certificateFile(certificate), .source = "Example Server",
                .package = "chrono-example", .programFile = "/usr/bin/chrono-example"};
    }
    // Looks by hand and waits for the answer.
    static void look(CUpdater& updater, InstallKind kind = InstallKind::Deb)
    {
        updater.setInstallKindForTests(kind);
        updater.checkNow();
        QTRY_VERIFY_WITH_TIMEOUT(!updater.isChecking(), 5000);
    }
    static QList<QQuickItem*> shownItems()
    {
        QList<QQuickItem*> all;
        for (QWindow* each : QGuiApplication::allWindows()) {
            if (auto* window = qobject_cast<QQuickWindow*>(each); window != nullptr && window->isVisible())
                all.append(window->contentItem());
        }
        for (qsizetype index = 0; index < all.size(); ++index) {
            for (QQuickItem* child : all.at(index)->childItems()) {
                if (child->isVisible())
                    all.append(child);
            }
        }
        return all;
    }
    static QStringList shownTexts()
    {
        QStringList texts;
        for (const QQuickItem* each : shownItems()) {
            if (const QString text = each->property("text").toString(); !text.isEmpty())
                texts.append(text);
        }
        return texts;
    }

    QTemporaryDir m_folder;
    QSettings m_settings{m_folder.filePath("settings.ini"), QSettings::IniFormat};

private slots:
    void init() { m_settings.clear(); }

    void theListOfTheOwnServerIsRead_data()
    {
        QTest::addColumn<QByteArray>("ofTheServer");
        QTest::addColumn<QByteArray>("key");
        QTest::addColumn<QByteArray>("handedIn");
        QTest::newRow("its own certificate") << kCertificateOfTheServer << kKeyOfTheServer << kCertificateOfTheServer;
        QTest::newRow("signed by the authority that is handed in") << kSignedCertificate << kSignedKey << kAuthorityCertificate;
    }
    void theListOfTheOwnServerIsRead()
    {
        QFETCH(const QByteArray, ofTheServer);
        QFETCH(const QByteArray, key);
        QFETCH(const QByteArray, handedIn);
        WebServer server(true);
        server.useCertificate(ofTheServer, key);
        server.answer([&](QTcpSocket* socket, const WebServer::Request&) { WebServer::send(socket, WebServer::page(list(server.address("/a.deb"), "new"))); });
        CUpdater updater(program(server.address("/versions.json"), handedIn), m_settings);
        look(updater);
        QCOMPARE(updater.state(), State::Available);
        QCOMPARE(updater.newVersion(), "2.0.0");
        QCOMPARE(server.requests().size(), 1);
        QCOMPARE(server.requests().first().path, "/versions.json");
    }

    void everyOtherCertificateIsRefused_data()
    {
        QTest::addColumn<QByteArray>("ofTheServer");
        QTest::addColumn<QByteArray>("key");
        QTest::addColumn<QByteArray>("handedIn");
        QTest::newRow("none handed in") << kCertificateOfTheServer << kKeyOfTheServer << QByteArray();
        QTest::newRow("another one") << kOtherCertificate << kOtherKey << kCertificateOfTheServer;
        QTest::newRow("a wrong name") << kWrongNameCertificate << kWrongNameKey << kWrongNameCertificate;
        QTest::newRow("expired") << kExpiredCertificate << kExpiredKey << kExpiredCertificate;
        QTest::newRow("a file without a certificate") << kCertificateOfTheServer << kKeyOfTheServer << QByteArray("no certificate");
    }
    void everyOtherCertificateIsRefused()
    {
        QFETCH(const QByteArray, ofTheServer);
        QFETCH(const QByteArray, key);
        QFETCH(const QByteArray, handedIn);
        WebServer server(true);
        server.useCertificate(ofTheServer, key);
        server.answer([&](QTcpSocket* socket, const WebServer::Request&) { WebServer::send(socket, WebServer::page(list(server.address("/a.deb"), "new"))); });
        CUpdater updater(program(server.address("/versions.json"), handedIn), m_settings);
        look(updater);
        QCOMPARE(updater.state(), State::Unreachable);
        QCOMPARE(updater.message(), "Example Server could not be reached. Is this computer connected to the network?");
        QCOMPARE(server.requests().size(), 0);
    }

    // The other server has the very same certificate, so only its address tells them apart.
    void theCertificateIsTrustedForNoOtherServer()
    {
        WebServer other(true);
        WebServer server(true);
        bool isListThere = true;
        other.answer([&](QTcpSocket* socket, const WebServer::Request&) { WebServer::send(socket, WebServer::page("new")); });
        server.answer([&](QTcpSocket* socket, const WebServer::Request& request) {
            if (isListThere && request.path == "/versions.json")
                sendOn(socket, other.address("/versions.json"));
            else if (request.path == "/versions.json")
                WebServer::send(socket, WebServer::page(list(other.address("/a.deb"), "new")));
        });
        CUpdater updater(program(server.address("/versions.json")), m_settings);
        updater.downloadToForTests(m_folder.path());
        look(updater);
        QCOMPARE(updater.state(), State::Unreachable);
        isListThere = false;
        look(updater);
        QCOMPARE(updater.state(), State::Available);
        updater.download();
        QTRY_COMPARE_WITH_TIMEOUT(updater.state(), State::Available, 5000);
        QCOMPARE(updater.problem(), "The download did not complete. Nothing was installed. Choose Update to try again.");
        QCOMPARE(other.requests().size(), 0);
        QVERIFY(!QFile::exists(m_folder.filePath("chrono-example-2.0.0-amd64.deb.part")));
    }

    void anAnswerNeverLeadsAwayFromHttps()
    {
        WebServer open(false);
        WebServer server(true);
        server.answer([&](QTcpSocket* socket, const WebServer::Request&) { sendOn(socket, open.address("/versions.json")); });
        CUpdater updater(program(server.address("/versions.json")), m_settings);
        look(updater);
        QCOMPARE(updater.state(), State::Unreachable);
        QCOMPARE(open.requests().size(), 0);
        // An own address without https is not asked at all.
        CUpdater plain(program(open.address("/versions.json")), m_settings);
        QTest::ignoreMessage(QtWarningMsg, QRegularExpression("no https address"));
        look(plain);
        QCOMPARE(plain.state(), State::Unreachable);
        QCOMPARE(open.requests().size(), 0);
    }

    void aServerThatSendsOnInCirclesEnds()
    {
        WebServer server(true);
        server.answer([&](QTcpSocket* socket, const WebServer::Request&) { sendOn(socket, server.address("/versions.json")); });
        CUpdater updater(program(server.address("/versions.json")), m_settings);
        look(updater);
        QCOMPARE(updater.state(), State::Unreachable);
    }

    // The list and the file each stand elsewhere on the same server. Nothing is installed without a click.
    void aFileIsFetchedAndChecked()
    {
        const QByteArray contents(300000, 'x');
        QByteArray counted = contents;
        WebServer server(true);
        server.answer([&](QTcpSocket* socket, const WebServer::Request& request) {
            if (request.path == "/versions.json")
                sendOn(socket, server.address("/now/versions.json"));
            else if (request.path == "/now/versions.json")
                WebServer::send(socket, WebServer::page(list(server.address("/a.deb"), contents, {}, counted)));
            else if (request.path == "/a.deb")
                sendOn(socket, server.address("/now/a.deb"));
            else
                WebServer::send(socket, WebServer::page(contents));
        });
        const QString saved = m_folder.filePath("chrono-example-2.0.0-amd64.deb");
        CUpdater updater(program(server.address("/versions.json")), m_settings);
        updater.downloadToForTests(m_folder.path());
        QSignalSpy quit(&updater, &CUpdater::quitRequested);
        look(updater);
        updater.download();
        QTRY_COMPARE_WITH_TIMEOUT(updater.state(), State::Downloaded, 5000);
        QFile file(saved);
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.readAll(), contents);
        file.close();
        QTest::qWait(50);
        QCOMPARE(updater.state(), State::Downloaded);
        QCOMPARE(quit.count(), 0);
        QVERIFY(QFile::remove(saved));

        // Another fingerprint than that of the file: it isn't kept.
        counted = "something else";
        updater.putAside();
        look(updater);
        updater.download();
        QTRY_COMPARE_WITH_TIMEOUT(updater.state(), State::Available, 5000);
        QCOMPARE(updater.problem(), "The downloaded file does not match the fingerprint from Example Server, so it was not kept and nothing was installed.");
        QVERIFY(!QFile::exists(saved));
        QVERIFY(!QFile::exists(saved + ".part"));
    }

    void theTextsHaveTheNameOfThePlace()
    {
        WebServer server(true);
        QByteArray status = "404 Not Found";
        server.answer([&](QTcpSocket* socket, const WebServer::Request&) { WebServer::send(socket, WebServer::page("<p>Hello</p>", "", status)); });
        CUpdater::Program facts = program(server.address("/versions.json"));
        {
            CUpdater updater(facts, m_settings);
            look(updater);
            QCOMPARE(updater.message(), "Example Server did not answer the question (error 404). Try again later.");
            status = "200 OK";
            look(updater);
            QCOMPARE(updater.message(), "Example Server could not be reached: the answer was not a list of versions. Try again later.");
        }
        // Without a name it is that of the server.
        facts.source.clear();
        CUpdater updater(facts, m_settings);
        QCOMPARE(updater.source(), "127.0.0.1");
        // GitHub needs none.
        const CUpdater ofGitHub({"Chrono Example", "owner/chrono-example", "1.0.0"}, m_settings);
        QCOMPARE(ofGitHub.source(), QString());
    }

    void theReleaseNotesStandOnTheSameServer_data()
    {
        QTest::addColumn<QString>("page");
        QTest::addColumn<QString>("shown");
        QTest::newRow("none") << "" << "";
        QTest::newRow("there") << "https://updates.example:8443/notes/2.0.0" << "https://updates.example:8443/notes/2.0.0";
        QTest::newRow("another server") << "https://other.example:8443/notes" << "";
        QTest::newRow("another door of it") << "https://updates.example/notes" << "";
        QTest::newRow("a name that begins alike") << "https://updates.example.other:8443/notes" << "";
        QTest::newRow("not https") << "http://updates.example:8443/notes" << "";
        QTest::newRow("on GitHub") << "https://github.com/owner/chrono-example/releases/tag/2.0.0" << "";
    }
    void theReleaseNotesStandOnTheSameServer()
    {
        QFETCH(const QString, page);
        QFETCH(const QString, shown);
        CUpdater updater(program(QUrl("https://updates.example:8443/versions.json")), m_settings);
        updater.setInstallKindForTests(InstallKind::Deb);
        updater.answerForTests(list(QUrl("https://updates.example:8443/a.deb"), "new", page), true);
        QCOMPARE(updater.state(), State::Available);
        QCOMPARE(updater.releasePage(), shown);
    }

    void thePackageAndItsProgramFile()
    {
        CUpdater::Program facts = program(QUrl("https://updates.example/versions.json"));
        const CUpdater own(facts, m_settings);
        QCOMPARE(own.installKindFrom("/usr/bin", true, false), InstallKind::Deb);
        QCOMPARE(own.installKindFrom("/usr/bin", false, true), InstallKind::Rpm);
        QCOMPARE(own.installKindFrom("/usr/bin", false, false), InstallKind::None);
        QCOMPARE(own.installKindFrom("/opt/chrono-example", true, false), InstallKind::None);
        facts.programFile.clear();
        const CUpdater inOpt(facts, m_settings);
        QCOMPARE(inOpt.installKindFrom("/opt/chrono-example", true, false), InstallKind::Deb);
        QCOMPARE(inOpt.installKindFrom("/usr/bin", true, false), InstallKind::None);
        // Nobody said which package it is.
        facts.package.clear();
        const CUpdater unknown(facts, m_settings);
        QCOMPARE(unknown.installKindFrom("/opt", true, true), InstallKind::None);
#ifndef Q_OS_WIN
        // Restart starts the installed file, also when the one that is named is a link to it.
        facts.package = "chrono-example";
        facts.programFile = QCoreApplication::applicationFilePath();
        QCOMPARE(CUpdater(facts, m_settings).installedProgramFile(), facts.programFile);
        const QString link = m_folder.filePath("chrono-example");
        QVERIFY(QFile::link(QCoreApplication::applicationFilePath(), link));
        facts.programFile = link;
        QCOMPARE(CUpdater(facts, m_settings).installedProgramFile(), link);
#endif
    }

    void onlyTheFileOfThePackageIsItsUpdate()
    {
        using namespace CUpdateCheck;
        const auto version = [](const Version& number, const QStringList& names) {
            Release release;
            release.version = number;
            for (const QString& name : names)
                release.files.append({.name = name, .address = "https://updates.example/" + name, .sha256 = {}, .size = 1});
            return release;
        };
        const QList<Release> all{version({1, 0, 3}, {"chrono-example-server-1.0.3-amd64.deb", "chrono-example-1.0.2-amd64.deb"}),
                                 version({1, 0, 2}, {"chrono-example-server-1.0.2-amd64.deb", "chrono-example-1.0.2-amd64.deb", "chrono-example-1.0.2-x86_64.rpm",
                                                     "chrono-example-server-1.0.2-x64-setup.exe", "chrono-example-1.0.2-x64-setup.exe"})};
        const auto nameOf = [&all](InstallKind kind, const QString& package) {
            const auto offer = newestUpdate(all, kind, {1, 0, 0}, {}, package);
            return offer ? offer->file.name : QString();
        };
        QCOMPARE(nameOf(InstallKind::Deb, "chrono-example"), "chrono-example-1.0.2-amd64.deb");
        QCOMPARE(nameOf(InstallKind::Deb, "chrono-example-server"), "chrono-example-server-1.0.3-amd64.deb");
        QCOMPARE(nameOf(InstallKind::Rpm, "chrono-example"), "chrono-example-1.0.2-x86_64.rpm");
        QCOMPARE(nameOf(InstallKind::Setup, "chrono-example"), "chrono-example-1.0.2-x64-setup.exe");
        QCOMPARE(nameOf(InstallKind::Rpm, "chrono-example-server"), QString());
        // Without a name it is the first with the ending, as before.
        QCOMPARE(nameOf(InstallKind::Deb, {}), "chrono-example-server-1.0.3-amd64.deb");
    }

    // A program asks: whatever How often says, only a new version is seen.
    void aSilentCheckShowsOnlyANewVersion()
    {
        WebServer server(true);
        QByteArray answer = "[]";
        server.answer([&](QTcpSocket* socket, const WebServer::Request&) { WebServer::send(socket, WebServer::page(answer)); });
        CUpdater updater(program(server.address("/versions.json")), m_settings);
        updater.setInstallKindForTests(InstallKind::Deb);
        // The next automatic check isn't due yet.
        m_settings.setValue("update/when_the_last_check_was_answered", QDateTime::currentDateTime().toString(Qt::ISODate));
        QSignalSpy changed(&updater, &CUpdater::stateChanged);
        QSignalSpy offered(&updater, &CUpdater::offered);
        int looks = 0;
        const auto lookSilently = [&] {
            updater.checkSilently();
            ++looks;
            QTRY_COMPARE_WITH_TIMEOUT(server.requests().size(), looks, 5000);
            QTest::qWait(100);
        };
        lookSilently();                      // nothing new
        answer = "no list";
        lookSilently();                      // an error
        QCOMPARE(changed.count(), 0);
        QCOMPARE(updater.answer(), QString());
        // The answer of Check Now stays readable.
        answer = "[]";
        look(updater);
        ++looks;
        changed.clear();
        const QString upToDate = updater.answer();
        QCOMPARE(upToDate, "You have the newest version, 1.0.0.");
        lookSilently();
        QCOMPARE(changed.count(), 0);
        QCOMPARE(updater.answer(), upToDate);

        answer = list(server.address("/a.deb"), "new");
        lookSilently();
        QCOMPARE(updater.state(), State::Available);
        QCOMPARE(offered.count(), 1);
        QCOMPARE(offered.first().first().toBool(), false);
        updater.skipThisVersion();
        lookSilently();
        QCOMPARE(updater.state(), State::Idle);
        QCOMPARE(offered.count(), 1);

        // With Never it asks nothing; Check Now still works.
        updater.setHowOften(CUpdater::HowOften::Never);
        updater.checkSilently();
        QTest::qWait(100);
        QCOMPARE(server.requests().size(), looks);
        look(updater);
        QCOMPARE(updater.state(), State::Available);

        // A copy that isn't from a package asks nothing and says nothing.
        updater.putAside();
        updater.setHowOften(CUpdater::HowOften::Daily);
        updater.setInstallKindForTests(InstallKind::None);
        changed.clear();
        updater.checkSilently();
        QTest::qWait(100);
        QCOMPARE(server.requests().size(), looks + 1);
        QCOMPARE(changed.count(), 0);
    }

    void aSilentCheckWhileAnOfferStands()
    {
        WebServer server(true);
        QByteArray answer = list(server.address("/a.deb"), "new");
        server.answer([&](QTcpSocket* socket, const WebServer::Request&) { WebServer::send(socket, WebServer::page(answer)); });
        CUpdater updater(program(server.address("/versions.json")), m_settings);
        updater.downloadToForTests(m_folder.path());
        look(updater);
        QCOMPARE(updater.newVersion(), "2.0.0");
        QSignalSpy changed(&updater, &CUpdater::stateChanged);
        QSignalSpy offered(&updater, &CUpdater::offered);
        int looks = 1;
        for (const QByteArray& each : {answer, QByteArray("[]"), QByteArray("no list")}) {
            answer = each;
            updater.checkSilently();
            ++looks;
            QTRY_COMPARE_WITH_TIMEOUT(server.requests().size(), looks, 5000);
            QTest::qWait(100);
            QCOMPARE(changed.count(), 0);
            QCOMPARE(updater.newVersion(), "2.0.0");
        }
        answer = list(server.address("/a.deb"), "new").replace("2.0.0", "3.0.0");
        updater.checkSilently();
        QTRY_COMPARE_WITH_TIMEOUT(updater.newVersion(), "3.0.0", 5000);
        QCOMPARE(updater.message(), "Version 3.0.0 is available. You have version 1.0.0.");
        QCOMPARE(offered.count(), 1);

        // Closed while a silent check is under way: it doesn't come back at once.
        updater.checkSilently();
        updater.putAside();
        QTest::qWait(300);
        QCOMPARE(updater.state(), State::Idle);
        QCOMPARE(offered.count(), 1);

        // From the click on Update on nothing changes, also when it was asked just before.
        look(updater);
        const qsizetype asked = server.requests().size();
        updater.downloadingForTests(0.5);
        updater.checkSilently();
        updater.downloadedForTests("a.deb");
        updater.checkSilently();
        updater.installingForTests();
        updater.checkSilently();
        updater.installAnsweredForTests(true, {});
        updater.checkSilently();
        QTest::qWait(100);
        QCOMPARE(server.requests().size(), asked);
        QCOMPARE(updater.state(), State::Installed);
    }

    void aSilentCheckThatComesDuringALookIsFollowedByTheAnswer()
    {
        WebServer server(true);
        const QByteArray version2 = list(server.address("/a.deb"), "new");
        server.answer([&](QTcpSocket* socket, const WebServer::Request&) { WebServer::send(socket, WebServer::page(version2)); });
        CUpdater updater(program(server.address("/versions.json")), m_settings);
        updater.setInstallKindForTests(InstallKind::Deb);
        updater.checkSilently();
        QTRY_COMPARE_WITH_TIMEOUT(updater.state(), State::Available, 5000);
        // Update is clicked while it looks: the answer changes nothing any more.
        updater.checkSilently();
        updater.downloadingForTests(0.5);
        QSignalSpy changed(&updater, &CUpdater::stateChanged);
        QTRY_COMPARE_WITH_TIMEOUT(server.requests().size(), 2, 5000);
        QTest::qWait(100);
        QCOMPARE(updater.state(), State::Downloading);
        QCOMPARE(changed.count(), 0);
    }

    // However often it was asked during another check, it looks once more after it.
    void aSilentCheckDuringAnotherCheckLooksOnceMore()
    {
        WebServer server(true);
        server.answer([&](QTcpSocket* socket, const WebServer::Request&) { WebServer::send(socket, WebServer::page("[]")); });
        CUpdater updater(program(server.address("/versions.json")), m_settings);
        updater.setInstallKindForTests(InstallKind::Deb);
        updater.checkNow();
        for (int time = 0; time < 5; ++time)
            updater.checkSilently();
        QTRY_COMPARE_WITH_TIMEOUT(server.requests().size(), 2, 5000);
        QTest::qWait(200);
        QCOMPARE(server.requests().size(), 2);
        QCOMPARE(updater.answer(), "You have the newest version, 1.0.0.");
        // During a silent one too.
        for (int time = 0; time < 5; ++time)
            updater.checkSilently();
        QTRY_COMPARE_WITH_TIMEOUT(server.requests().size(), 4, 5000);
        QTest::qWait(200);
        QCOMPARE(server.requests().size(), 4);
    }

    void aSilentCheckAtTheStartWaitsForThePackageRecords()
    {
        WebServer server(true);
        server.answer([&](QTcpSocket* socket, const WebServer::Request&) { WebServer::send(socket, WebServer::page(list(server.address("/a.deb"), "new"))); });
        CUpdater updater(program(server.address("/versions.json")), m_settings);
        updater.installKindAskedForTests();
        updater.checkSilently();
        QTest::qWait(100);
        QCOMPARE(server.requests().size(), 0);
        QCOMPARE(updater.state(), State::Idle);
        updater.installKindAnsweredForTests(InstallKind::Deb);
        QTRY_COMPARE_WITH_TIMEOUT(updater.state(), State::Available, 5000);
    }

    void theWindowsNeverNameGitHub()
    {
        WebServer server(true);
        QByteArray answer;
        server.answer([&](QTcpSocket* socket, const WebServer::Request& request) {
            if (request.path != "/a.deb") // a download that takes its time
                WebServer::send(socket, WebServer::page(answer));
        });
        CProgram::start({.name = "Chrono Example", .version = "1.0.0", .repository = {}, .settings = &m_settings, .updateAddress = server.address("/versions.json").toString(),
                         .updateCertificate = certificateFile(kCertificateOfTheServer), .updateSource = "Example & Server", .packageName = "chrono-example"});
        CUpdater* updater = CProgram::instance()->updater();
        QVERIFY(updater != nullptr);
        QCOMPARE(CProgram::instance()->repositoryUrl(), QString());
        updater->setInstallKindForTests(InstallKind::Deb);
        QQmlEngine engine;
        QQmlComponent component(&engine);
        component.setData(R"(
            import Chrono.Quick
            CWindow {
                id: window
                visible: true
                readonly property var about: aboutBox
                CUpdateSteps { window: window }
                CAboutBox { id: aboutBox; transientParent: window }
            })", QUrl());
        const std::unique_ptr<QObject> window(component.create());
        QVERIFY2(window != nullptr, qPrintable(component.errorString()));
        auto* about = window->property("about").value<QObject*>();
        QVERIFY(QMetaObject::invokeMethod(about, "open"));
        QTRY_VERIFY(shownTexts().contains("Check for Update"));
        QVERIFY(!shownTexts().join('\n').contains("github", Qt::CaseInsensitive));
        const QUrl file = server.address("/a.deb");
        const QString notes = server.address("/notes").toString();

        const auto hasLink = [] { return shownTexts().join('\n').contains("<a href=\"https"); };
        updater->answerForTests(list(file, "new"), true);
        QTRY_VERIFY(shownTexts().contains("Version 2.0.0 is available. You have version 1.0.0."));
        QVERIFY(!shownTexts().contains("Check for Update"));
        QVERIFY(!hasLink());
        QVERIFY(!shownTexts().join('\n').contains("github", Qt::CaseInsensitive));

        updater->answerForTests(list(file, "new", notes), true);
        QTRY_VERIFY(hasLink());
        QVERIFY2(shownTexts().contains("<a href=\"" + notes + "\">What is new in version 2.0.0 (on Example &amp; Server)</a>"),
                 qPrintable(shownTexts().join('\n')));
        QVERIFY(!shownTexts().join('\n').contains("github", Qt::CaseInsensitive));

        // A silent check finds a newer one: the window that stands there shows it, and no other opens.
        const QWindowList before = QGuiApplication::allWindows();
        QSignalSpy hidden(shownItems().last()->window(), &QWindow::visibleChanged);
        answer = list(file, "new", notes).replace("2.0.0", "3.0.0");
        updater->checkSilently();
        QTRY_VERIFY(shownTexts().contains("Version 3.0.0 is available. You have version 1.0.0."));
        QVERIFY(shownTexts().contains("<a href=\"" + notes + "\">What is new in version 3.0.0 (on Example &amp; Server)</a>"));
        QCOMPARE(hidden.count(), 0);
        QCOMPARE(QGuiApplication::allWindows(), before);

        // Stop closes the window while the offer stands: a newer version brings it back.
        const auto click = [](const QString& words) {
            for (QQuickItem* each : shownItems()) {
                if (each->property("text").toString() == words && each->inherits("QQuickAbstractButton")) {
                    QTest::mouseClick(each->window(), Qt::LeftButton, {}, each->mapToScene({each->width() / 2, each->height() / 2}).toPoint());
                    return true;
                }
            }
            return false;
        };
        updater->downloadToForTests(m_folder.path());
        QVERIFY(click("Update"));
        QTRY_VERIFY(shownTexts().contains("Stop"));
        QVERIFY(click("Stop"));
        QTRY_VERIFY(shownTexts().join('\n').contains("The download has been stopped."));
        QVERIFY(click("Close"));
        QTRY_VERIFY(!shownTexts().join('\n').contains("The download has been stopped."));
        answer = list(file, "new", notes).replace("2.0.0", "4.0.0");
        updater->checkSilently();
        QTRY_VERIFY(shownTexts().contains("Version 4.0.0 is available. You have version 1.0.0."));
        updater->putAside();
    }
};

QTEST_MAIN(TestOwnUpdateAddress)

#include "test_own_update_address.moc"
