CREATE TABLE students (
    student_id SERIAL PRIMARY KEY,
    name VARCHAR(50),
    branch VARCHAR(50),
    gpa FLOAT,
    career_goal VARCHAR(50)
);

CREATE TABLE interests (
    interest_id SERIAL PRIMARY KEY,
    interest_name VARCHAR(50)
);

CREATE TABLE student_interests (
    student_id INT REFERENCES students(student_id),
    interest_id INT REFERENCES interests(interest_id)
);

CREATE TABLE courses (
    course_id SERIAL PRIMARY KEY,
    course_name VARCHAR(100),
    department VARCHAR(50),
    min_gpa FLOAT,
    difficulty INT,
    career_alignment VARCHAR(50)
);

CREATE TABLE course_tags (
    course_id INT REFERENCES courses(course_id),
    interest_id INT REFERENCES interests(interest_id)
);
