#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(MyTests, Aggregate) {
    std::vector<std::string> input = {"name4", "name0", "name1", "name0", "name2", "name0", "name1"};

    auto result =
        AsDataFlow(input)
            | AggregateByKey(
                std::string{""},
                [](const std::string&, std::string& a) { a += "1"; },
                [](const std::string& token) { return token; }
            )
            | AsVector();

    ASSERT_THAT(
        result,
        ::testing::ElementsAre(
            std::make_pair("name4", "1"),
            std::make_pair("name0", "111"),
            std::make_pair("name1", "11"),
            std::make_pair("name2", "1")
        )
    );
}

TEST(MyTests, DropNullopt) {
    std::vector<std::optional<std::optional<int>>> input = {1, std::nullopt, 1, std::nullopt, 1};
    auto result = AsDataFlow(input) | DropNullopt() | AsVector();
    ASSERT_THAT(result, testing::ElementsAre(1, 1, 1));
}

TEST(MyTests, FromHead) {
    std::vector<std::pair<int, int>> adj = {{1, 3}, {2, 3}, {3, 4}, {4, 2}};
    std::vector<std::pair<int, int>> adj2 = {{1, 3}, {2, 1}, {3, 4}, {4, 2}};
    auto result = AsDataFlow(adj) | Transform([](std::pair<int, int> p){
        std::stringstream ss;
        ss << std::to_string(p.first) << "|" << std::to_string(p.second);
        return ss;})
    | Split("|") | AggregateByKey(0, [](const std::string& str, int& counter){counter++;}, [](const std::string& str){return str;})
    | Transform([](const std::pair<std::string, int>& p){return p.second % 2 == 0;});

    auto result2 = AsDataFlow(adj2) | Transform([](std::pair<int, int> p){
        std::stringstream ss;
        ss << std::to_string(p.first) << "|" << std::to_string(p.second);
        return ss;})
    | Split("|") | AggregateByKey(0, [](const std::string& str, int& counter){counter++;}, [](const std::string& str){return str;})
    | Transform([](const std::pair<std::string, int>& p){return p.second % 2 == 0;});
    bool ans = true;
    bool ans2 = true;
    for (bool obj : result) {
        if (!obj) {
            ans = false;
            break;
        }
    }
    for (bool obj : result2) {
        if (!obj) {
            ans2 = false;
            break;
        }
    }
    ASSERT_EQ(ans, false);
    ASSERT_EQ(ans2, true);
}

TEST(MyTests, Files) {
    std::filesystem::path dir_path = std::filesystem::current_path() / "my_directory";
    std::filesystem::path sub_dir_path = dir_path / "a";

    if (!std::filesystem::exists(dir_path)) {
        std::filesystem::create_directory(dir_path);
    }

    if (!std::filesystem::exists(sub_dir_path)) {
        std::filesystem::create_directory(sub_dir_path);
    }

    std::ofstream file(dir_path / "file.txt");
    std::ofstream sub_file(sub_dir_path / "file_b.txt");

    file << "kirill vodu kirill kirill kirill";
    sub_file << "kirill vodu kirill vodu vodu";

    file.close();
    sub_file.close();

    auto result1 = Dir(dir_path, true) 
    | Filter([](const std::filesystem::path& p){ return p.extension() == ".txt"; })
    | OpenFiles()
    | Split(" ")
    | AggregateByKey(
        0uz, 
        [](const std::string&, size_t& count) { ++count;},
        [](const std::string& token) { return token;}
      )
    | AsVector();

    auto result2 = Dir(dir_path, false) 
    | Filter([](const std::filesystem::path& p){ return p.extension() == ".txt"; })
    | OpenFiles()
    | Split(" ")
    | AggregateByKey(
        0uz, 
        [](const std::string&, size_t& count) { ++count;},
        [](const std::string& token) { return token;}
      )
    | AsVector();

    ASSERT_THAT(
        result1,
        ::testing::ElementsAre(
            std::make_pair("kirill", 6),
            std::make_pair("vodu", 4)
        )
    );

    ASSERT_THAT(
        result2,
        ::testing::ElementsAre(
            std::make_pair("kirill", 4),
            std::make_pair("vodu", 1)
        )
    );
}

TEST(MyTests, Out) {
    std::vector<int> vec = {1, 2, 5, 3, 6, 8};
    std::stringstream ss;
    auto a = AsDataFlow(vec) | Out(ss);
    ASSERT_EQ(ss.str(), "1 2 5 3 6 8 ");
}


