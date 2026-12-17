#include <doctest/doctest.h>

#include "core/game.h"
#include "core/minigames.h"

#include <sstream>
#include <string>
#include <stdexcept>

// Parse a generated math question and calculate its answer
int calculate_answer(const std::string& question) {
    std::istringstream stream(question);

    int num_a;
    int num_b;
    char operation;

    // Handle optional "math :" prefix
    std::string input = question;

    if (input.starts_with("math :")) {
        input = input.substr(6);
    }

    std::istringstream math_stream(input);

    if (!(math_stream >> num_a >> operation >> num_b)) {
        throw std::runtime_error("Invalid math question: " + question);
    }

    switch (operation) {
        case '+':
            return num_a + num_b;

        case '-':
            return num_a - num_b;

        case 'x':
            return num_a * num_b;

        default:
            throw std::runtime_error("Unknown math operator");
    }
}

// --------------------------------------------------
// TEST 1: Question generation
// --------------------------------------------------

TEST_CASE("MiniGames generates valid math questions") {

    GameManager manager;
    MiniGames games(manager);

    for (int i = 0; i < 100; i++) {

        std::string question = games.generate_math_question();

        std::istringstream stream(question);

        int num_a;
        int num_b;
        char operation;

        REQUIRE(static_cast<bool>(stream >> num_a >> operation >> num_b));

        CHECK(num_a >= 1);
        CHECK(num_a <= 10);

        CHECK(num_b >= 1);
        CHECK(num_b <= 10);

        CHECK((
            operation == '+' ||
            operation == '-' ||
            operation == 'x'
        ));
    }
}


// --------------------------------------------------
// TEST 2: Correct answers
// --------------------------------------------------

TEST_CASE("MiniGames accepts correct math answers") {

    GameManager manager;
    MiniGames games(manager);

    for (int i = 0; i < 100; i++) {

        std::string question = games.generate_math_question();

        int correct_answer = calculate_answer(question);

        CHECK(
            games.math_game(std::to_string(correct_answer))
        );
    }
}


// --------------------------------------------------
// TEST 3: Incorrect answers
// --------------------------------------------------

TEST_CASE("MiniGames rejects incorrect math answers") {

    GameManager manager;
    MiniGames games(manager);

    for (int i = 0; i < 100; i++) {

        std::string question = games.generate_math_question();

        int correct_answer = calculate_answer(question);

        int wrong_answer = correct_answer + 1;

        CHECK_FALSE(
            games.math_game(std::to_string(wrong_answer))
        );
    }
}


// --------------------------------------------------
// TEST 4: pick_game
// --------------------------------------------------

TEST_CASE("MiniGames pick_game returns a valid math question") {

    GameManager manager;
    MiniGames games(manager);

    std::string question = games.pick_game();

    CHECK_FALSE(question.empty());

    CHECK_NOTHROW(calculate_answer(question));
}


// --------------------------------------------------
// TEST 5: send_answer correct
// --------------------------------------------------

TEST_CASE("MiniGames send_answer accepts correct answers") {

    GameManager manager;
    MiniGames games(manager);

    std::string question = games.pick_game();

    int correct_answer = calculate_answer(question);

    CHECK(
        games.send_answer(std::to_string(correct_answer))
    );
}


// --------------------------------------------------
// TEST 6: send_answer incorrect
// --------------------------------------------------

TEST_CASE("MiniGames send_answer rejects incorrect answers") {

    GameManager manager;
    MiniGames games(manager);

    std::string question = games.pick_game();

    int correct_answer = calculate_answer(question);

    CHECK_FALSE(
        games.send_answer(std::to_string(correct_answer + 1))
    );
}


// --------------------------------------------------
// TEST 7: Answer changes when a new question is generated
// --------------------------------------------------

TEST_CASE("MiniGames uses the latest generated question") {

    GameManager manager;
    MiniGames games(manager);

    std::string first_question = games.generate_math_question();

    int first_answer = calculate_answer(first_question);

    std::string second_question = games.generate_math_question();

    int second_answer = calculate_answer(second_question);

    // The latest answer should always be accepted
    CHECK(
        games.math_game(std::to_string(second_answer))
    );

    // Only check the old answer if the answers differ
    if (first_answer != second_answer) {

        CHECK_FALSE(
            games.math_game(std::to_string(first_answer))
        );
    }
}