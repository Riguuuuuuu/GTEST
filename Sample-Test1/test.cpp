#include "pch.h"
#include <cmath>

#define EXAMPLES 5
#define EPSILON 1e-6

using namespace std;

class Vector3D {
public:
    float x, y, z;

    Vector3D(float x, float y, float z) : x(x), y(y), z(z) {}

    float length() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    Vector3D normalize() const {
        float len = length();
        if (len == 0) return Vector3D(0, 0, 0); // unikamy dzielenia przez zero
        return Vector3D(x / len, y / len, z / len);
    }

    float dot(const Vector3D& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    Vector3D cross(const Vector3D& other) const {
        return Vector3D(
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        );
    }
};

::testing::AssertionResult VectorEqual(const Vector3D& v1, const Vector3D& v2) {
    if(abs(v1.x - v2.x)>EPSILON)
        return ::testing::AssertionFailure()
            << "x ró¿ne: " << v1.x << " vs " << v2.x;
    if(abs(v1.y - v2.y) > EPSILON)
        return ::testing::AssertionFailure()
        << "y ró¿ne: " << v1.y << " vs " << v2.y;
    if(abs(v1.z - v2.z) > EPSILON)
        return ::testing::AssertionFailure()
        << "z ró¿ne: " << v1.z << " vs " << v2.z;

    return ::testing::AssertionSuccess();

}

struct Test_constuctor {
    float x, y, z;
};

float length(Test_constuctor test_constuctor) {
    if (test_constuctor.x == 0 && test_constuctor.y == 0, test_constuctor.z == 0) { return 0; }
    return std::sqrt(
        test_constuctor.x * test_constuctor.x +
        test_constuctor.y * test_constuctor.y +
        test_constuctor.z * test_constuctor.z
    );
}

Test_constuctor normalize(const Test_constuctor& v) {
    float len = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (len > 0.0f) {
        return { v.x / len, v.y / len, v.z / len };
    }
    return { 0.0f, 0.0f, 0.0f }; // przypadek (0,0,0)
}

Test_constuctor* Vector_pre_constrctor() {
    Test_constuctor* test_constuctor = new Test_constuctor[EXAMPLES];

    // Wype³niamy przyk³adowymi floatami
    test_constuctor[0] = { 1.1f, 2.2f, 3.3f };
    test_constuctor[1] = { 4.4f, 5.5f, 6.6f };
    test_constuctor[2] = { 0, 0, 0 };
    test_constuctor[3] = { 10.1f, 11.2f, 12.3f };
    test_constuctor[4] = { 13.4f, 14.5f, 15.6f };
    return test_constuctor;
    }


TEST(VECTOR_TEST, CONSTRUCTOR) {
    Test_constuctor* test_constuctor = Vector_pre_constrctor();

    Vector3D test_vector(test_constuctor[0].x, test_constuctor[0].y, test_constuctor[0].z);

    EXPECT_EQ(test_vector.x, test_constuctor[0].x);
    EXPECT_EQ(test_vector.y, test_constuctor[0].y);
    EXPECT_EQ(test_vector.z, test_constuctor[0].z);

    EXPECT_EQ(test_vector.x, 1.1f);
    EXPECT_EQ(test_vector.y, 2.2f);
    EXPECT_EQ(test_vector.z, 3.3f);

    delete[] test_constuctor;
}

TEST(VECTOR_TEST, LENGTH) {
    Test_constuctor* test_constuctor = Vector_pre_constrctor();

    std::vector<Vector3D> vectors;  // wektor obiektów Vector3D
    vectors.reserve(EXAMPLES);       // rezerwacja miejsca (opcjonalnie)

    for (int i = 0; i < EXAMPLES; i++) {

        vectors.emplace_back(test_constuctor[i].x,
                                test_constuctor[i].y,
                                test_constuctor[i].z);

    }

    EXPECT_FLOAT_EQ(vectors[0].length(), length(test_constuctor[0]));
    EXPECT_FLOAT_EQ(vectors[1].length(), length(test_constuctor[1]));
    EXPECT_FLOAT_EQ(vectors[2].length(), length(test_constuctor[2]));
    EXPECT_FLOAT_EQ(vectors[3].length(), length(test_constuctor[3]));
    EXPECT_FLOAT_EQ(vectors[4].length(), length(test_constuctor[4]));

    delete[] test_constuctor;
}

TEST(VECTOR_TEST, NORMALIZE) {
    Test_constuctor* test_constuctor = Vector_pre_constrctor();

    std::vector<Vector3D> vectors;  // wektor obiektów Vector3D
    vectors.reserve(EXAMPLES);       // rezerwacja miejsca (opcjonalnie)

    for (int i = 0; i < EXAMPLES; i++) {

        vectors.emplace_back(test_constuctor[i].x,
                                test_constuctor[i].y,
                                test_constuctor[i].z);

    }
    vector<Vector3D> normalized;
    normalized.reserve(EXAMPLES);

    for (int i = 0; i < EXAMPLES; i++) {

        normalized.emplace_back(vectors[i].normalize());

    }

    EXPECT_TRUE(VectorEqual(normalized[0], Vector3D(normalize(test_constuctor[0]).x,
        normalize(test_constuctor[0]).y,
        normalize(test_constuctor[0]).z)));
    EXPECT_TRUE(VectorEqual(normalized[1], Vector3D(normalize(test_constuctor[1]).x,
        normalize(test_constuctor[1]).y,
        normalize(test_constuctor[1]).z)));
    EXPECT_TRUE(VectorEqual(normalized[2], Vector3D(normalize(test_constuctor[2]).x,
        normalize(test_constuctor[2]).y,
        normalize(test_constuctor[2]).z)));
    EXPECT_TRUE(VectorEqual(normalized[3], Vector3D(normalize(test_constuctor[3]).x,
        normalize(test_constuctor[3]).y,
        normalize(test_constuctor[3]).z)));
    EXPECT_TRUE(VectorEqual(normalized[4], Vector3D(normalize(test_constuctor[4]).x,
        normalize(test_constuctor[4]).y,
        normalize(test_constuctor[4]).z)));

    EXPECT_FALSE(VectorEqual(normalized[1], Vector3D(normalize(test_constuctor[4]).x,
        normalize(test_constuctor[4]).y,
        normalize(test_constuctor[4]).z)));
    EXPECT_FALSE(VectorEqual(normalized[2], Vector3D(normalize(test_constuctor[4]).x,
        normalize(test_constuctor[4]).y,
        normalize(test_constuctor[4]).z)));
    EXPECT_FALSE(VectorEqual(normalized[3], Vector3D(normalize(test_constuctor[4]).x,
        normalize(test_constuctor[4]).y,
        normalize(test_constuctor[4]).z)));
    EXPECT_FALSE(VectorEqual(normalized[0], Vector3D(normalize(test_constuctor[4]).x,
        normalize(test_constuctor[4]).y,
        normalize(test_constuctor[4]).z)));


    delete[] test_constuctor;
}