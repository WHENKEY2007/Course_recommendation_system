#include <iostream>
#include <vector>
#include <sstream>
#include <libpq-fe.h>

using namespace std;

int main() {
    PGconn* conn = PQconnectdb(
        "host=localhost port=5432 dbname=mydatabase user=postgres password=9966"
    );

    if (PQstatus(conn) != CONNECTION_OK) {
        cerr << "Connection failed:\n" << PQerrorMessage(conn);
        PQfinish(conn);
        return 1;
    }

    string name, branch, careerGoal;
    float gpa;

    cout << "Enter Name: ";
    getline(cin, name);

    cout << "Enter Branch: ";
    getline(cin, branch);

    cout << "Enter GPA: ";
    cin >> gpa;
    cin.ignore();

    cout << "Enter Career Goal (Job / Research / HigherStudies): ";
    getline(cin, careerGoal);

    const char* studentParams[4];
    studentParams[0] = name.c_str();
    studentParams[1] = branch.c_str();
    studentParams[2] = to_string(gpa).c_str();
    studentParams[3] = careerGoal.c_str();

    PGresult* res = PQexecParams(
        conn,
        "INSERT INTO students (name, branch, gpa, career_goal) VALUES ($1,$2,$3,$4) RETURNING student_id",
        4,
        nullptr,
        studentParams,
        nullptr,
        nullptr,
        0
    );

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        cerr << "Insert failed:\n" << PQerrorMessage(conn);
        PQclear(res);
        PQfinish(conn);
        return 1;
    }

    int studentId = stoi(PQgetvalue(res, 0, 0));
    PQclear(res);

    cout << "\nStudent registered successfully. ID = " << studentId << endl;

    // STEP 2 – Display Interests
    PGresult* interestRes = PQexec(conn, "SELECT interest_id, interest_name FROM interests");

    int rows = PQntuples(interestRes);
    cout << "\nAvailable Interests:\n";

    for (int i = 0; i < rows; i++) {
        cout << PQgetvalue(interestRes, i, 0)
             << ". " << PQgetvalue(interestRes, i, 1) << endl;
    }

    cout << "\nEnter interest IDs (comma separated): ";
    string input;
    getline(cin, input);

    stringstream ss(input);
    string token;

    while (getline(ss, token, ',')) {
        const char* interestParams[2];
        interestParams[0] = to_string(studentId).c_str();
        interestParams[1] = token.c_str();

        PGresult* mapRes = PQexecParams(
            conn,
            "INSERT INTO student_interests (student_id, interest_id) VALUES ($1,$2)",
            2,
            nullptr,
            interestParams,
            nullptr,
            nullptr,
            0
        );

        PQclear(mapRes);
    }

    cout << "\nInterests saved successfully.\n";

    cout << "\nRecommended Courses:\n";

const char* recParams[2];
recParams[0] = to_string(studentId).c_str();
recParams[1] = to_string(gpa).c_str();

PGresult* recRes = PQexecParams(
    conn,
    "SELECT c.course_name, COUNT(*) AS matches "
    "FROM courses c "
    "JOIN course_tags ct ON c.course_id = ct.course_id "
    "JOIN student_interests si ON ct.interest_id = si.interest_id "
    "WHERE si.student_id = $1 AND c.min_gpa <= $2 "
    "GROUP BY c.course_name "
    "ORDER BY matches DESC",
    2,
    nullptr,
    recParams,
    nullptr,
    nullptr,
    0
);

if (PQresultStatus(recRes) != PGRES_TUPLES_OK) {
    cerr << "Recommendation query failed:\n" << PQerrorMessage(conn);
    PQclear(recRes);
    PQfinish(conn);
    return 1;
}

int rRows = PQntuples(recRes);

if (rRows == 0) {
    cout << "No suitable courses found for your profile.\n";
} else {
    for (int i = 0; i < rRows; i++) {
        cout << "Course: " << PQgetvalue(recRes, i, 0)
             << " | Interest Matches: " << PQgetvalue(recRes, i, 1) << endl;
    }
}

PQclear(recRes);


    PQfinish(conn);
    return 0;
}
