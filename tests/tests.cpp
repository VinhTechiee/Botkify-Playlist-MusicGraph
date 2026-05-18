#include "doctest.h"
#include "src/MusicGraph.h"
#include "src/main.h"
#include <list>
#include <string>

using namespace std;

// ================= BUILD GRAPH =================
void buildSampleGraph(MusicGraph &botkify)
{
    // Add music library (6 songs)
    botkify.addSong("S01", "Chung Ta Cua Tuong Lai", "Son Tung M-TP", "Pop");
    botkify.addSong("S02", "Muon Roi Ma Sao Con", "Son Tung M-TP", "Pop");
    botkify.addSong("S03", "Don't Coi", "RPT Orijinn", "Rap");
    botkify.addSong("S04", "Thuy Trieu", "Quang Hung MasterD", "Pop-Dance");
    botkify.addSong("S05", "Waiting For You", "MONO", "Pop");
    botkify.addSong("S06", "Co Don Tren Sofa", "Ho Ngoc Ha", "Ballad");

    // Define connections
    botkify.addEdge("S01", "S02", 1.5, true);  // Bidirectional
    botkify.addEdge("S02", "S04", 3.0, false); // Unidirectional: S02 -> S04
    botkify.addEdge("S04", "S03", 2.0, true);  // Bidirectional
    botkify.addEdge("S01", "S05", 2.5, true);  // Bidirectional
    botkify.addEdge("S05", "S04", 1.0, true);  // Bidirectional
    // S06 has no connections (isolated vertex)
}

TEST_CASE("test_001")
{
    MusicGraph g;
    buildSampleGraph(g);

    ostringstream oss;
    streambuf *old = cout.rdbuf(oss.rdbuf());

    g.recommendRelatedSongs("S01");
    cout << "\n--- Test BFS from isolated node S06 ---\n";
    g.recommendRelatedSongs("S06");
    cout << "\n--- Test BFS from non-existent node ---\n";
    g.recommendRelatedSongs("S99");

    cout.rdbuf(old);

    // ===== expected =====
    string expected =
        "\n[1] SUGGEST RELATED SONGS FOR: [S01] Chung Ta Cua Tuong Lai - Son Tung M-TP\n"
        "-------------------------------------------------\n"
        "-> [S02] Muon Roi Ma Sao Con - Son Tung M-TP\n"
        "-> [S05] Waiting For You - MONO\n"
        "-> [S04] Thuy Trieu - Quang Hung MasterD\n"
        "-> [S03] Don't Coi - RPT Orijinn\n"

        "\n--- Test BFS from isolated node S06 ---\n"
        "\n[1] SUGGEST RELATED SONGS FOR: [S06] Co Don Tren Sofa - Ho Ngoc Ha\n"
        "-------------------------------------------------\n"

        "\n--- Test BFS from non-existent node ---\n";

    CHECK(oss.str() == expected);
}

TEST_CASE("test_002")
{
    MusicGraph g;
    buildSampleGraph(g);

    ostringstream oss;
    streambuf *old = cout.rdbuf(oss.rdbuf());

    g.generatePlaylistsByClusters();

    cout.rdbuf(old);

    string expected =
        "\n[2] CREATE PLAYLIST BY CLUSTERS (CONNECTED COMPONENTS)\n"
        "-------------------------------------------------\n"
        "=== Playlist 1 ===\n"
        "* [S01] Chung Ta Cua Tuong Lai - Son Tung M-TP\n"
        "* [S02] Muon Roi Ma Sao Con - Son Tung M-TP\n"
        "* [S05] Waiting For You - MONO\n"
        "* [S04] Thuy Trieu - Quang Hung MasterD\n"
        "* [S03] Don't Coi - RPT Orijinn\n"
        "=== Playlist 2 ===\n"
        "* [S06] Co Don Tren Sofa - Ho Ngoc Ha\n";

    CHECK(oss.str() == expected);
}

TEST_CASE("test_003")
{
    MusicGraph g;
    buildSampleGraph(g);

    ostringstream oss;
    streambuf *old = cout.rdbuf(oss.rdbuf());

    g.findSmoothTransition("S01", "S03");
    cout << "\n--- Test Dijkstra to isolated node ---\n";
    g.findSmoothTransition("S01", "S06");

    cout.rdbuf(old);

    string expected =
        "\n[3] SMOOTHEST TRANSITION (DIJKSTRA)\n"
        "From: [S01] Chung Ta Cua Tuong Lai - Son Tung M-TP\n"
        "To: [S03] Don't Coi - RPT Orijinn\n"
        "-------------------------------------------------\n"
        "-> Total Deviation (Cost): 5.5\n"
        "-> Playback Order:\n"
        "1. [S01] Chung Ta Cua Tuong Lai - Son Tung M-TP\n"
        "2. [S05] Waiting For You - MONO\n"
        "3. [S04] Thuy Trieu - Quang Hung MasterD\n"
        "4. [S03] Don't Coi - RPT Orijinn\n"
        "\n--- Test Dijkstra to isolated node ---\n"
        "\n[3] SMOOTHEST TRANSITION (DIJKSTRA)\n"
        "From: [S01] Chung Ta Cua Tuong Lai - Son Tung M-TP\n"
        "To: [S06] Co Don Tren Sofa - Ho Ngoc Ha\n"
        "-------------------------------------------------\n"
        "No transition path between these two songs.\n";

    CHECK(oss.str() == expected);
}

TEST_CASE("test_004")
{
    MusicGraph g;
    buildSampleGraph(g);

    ostringstream oss;
    streambuf *old = cout.rdbuf(oss.rdbuf());

    g.findMostPopularSong();

    cout.rdbuf(old);

    string expected =
        "\n[4] FIND NETWORK HUB SONG (IN-DEGREE)\n"
        "-------------------------------------------------\n"
        "-> Network Hub Song:\n"
        "[S04] Thuy Trieu - Quang Hung MasterD\n"
        "(In-degree: 3)\n";

    CHECK(oss.str() == expected);
}

TEST_CASE("test_005")
{
    MusicGraph g;
    buildSampleGraph(g);

    ostringstream oss;
    streambuf *old = cout.rdbuf(oss.rdbuf());

    g.detectMusicLoop();

    cout.rdbuf(old);

    string expected =
        "\n[5] DETECT MUSIC LOOP (DFS CYCLE DETECTION)\n"
        "-------------------------------------------------\n"
        "-> Music loop detected!\n"
        "-> Loop:\n"
        "[S01] Chung Ta Cua Tuong Lai - Son Tung M-TP\n"
        "[S02] Muon Roi Ma Sao Con - Son Tung M-TP\n"
        "[S01] Chung Ta Cua Tuong Lai - Son Tung M-TP\n";

    CHECK(oss.str() == expected);
}

TEST_CASE("test_006")
{
    MusicGraph dag;
    dag.addSong("A01", "Song A", "Artist A", "Pop");
    dag.addSong("A02", "Song B", "Artist B", "Rock");
    dag.addSong("A03", "Song C", "Artist C", "Jazz");

    // A01 -> A02 -> A03 (no cycle)
    dag.addEdge("A01", "A02", 1.0, false);
    dag.addEdge("A02", "A03", 2.0, false);

    ostringstream oss;
    streambuf *old = cout.rdbuf(oss.rdbuf());

    dag.detectMusicLoop();

    cout.rdbuf(old);

    string expected =
        "\n[5] DETECT MUSIC LOOP (DFS CYCLE DETECTION)\n"
        "-------------------------------------------------\n"
        "No music loop detected.\n";

    CHECK(oss.str() == expected);
}