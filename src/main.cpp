// TinyCarRenderer
// Educational CPU software renderer built incrementally to study the 3D graphics pipeline.
// Current scope: framebuffer drawing, clipping, rasterization, 3D transforms,
// OBJ loading, depth buffering, normals, and per-pixel lighting.

#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>
#include <limits>
#include <fstream>
#include <string>
#include <sstream>

#include <SDL3/SDL.h>

using namespace std;


// =============================================================================
// Math Types
// =============================================================================

struct vec
{
    float x;
    float y;

    vec operator+(const vec& other) const
    {
        return {
            x + other.x,
            y + other.y
        };
    }

    vec operator-(const vec& other) const
    {
        return {
            x - other.x,
            y - other.y
        };
    }

    vec operator*(float s) const
    {
        return {
            x * s,
            y * s
        };
    }

    vec operator/(float s) const
    {
        return {
            x / s,
            y / s
        };
    }

    vec operator+=(const vec& other)
    {
        x += other.x;
        y += other.y;

        return *this;
    }

    vec& operator-=(const vec& other)
    {
        x -= other.x;
        y -= other.y;

        return *this;
    }

    vec& operator*=(const vec& other)
    {
        x *= other.x;
        y *= other.y;

        return *this;
    }

    vec& operator/=(const vec& other)
    {
        x /= other.x;
        y /= other.y;

        return *this;
    }

    vec& operator+=(float s)
    {
        x += s;
        y += s;

        return *this;
    }

    vec& operator-=(float s)
    {
        x -= s;
        y -= s;

        return *this;
    }

    vec& operator*=(float s)
    {
        x *= s;
        y *= s;

        return *this;
    }

    vec& operator/=(float s)
    {
        x /= s;
        y /= s;

        return *this;
    }

    float magnitude() const
    {
        return sqrt(x * x + y * y);
    }

    vec normalized() const
    {
        return *this / magnitude();
    }

    float dot(const vec& other) const
    {
        return x * other.x + y * other.y;
    }

    bool operator==(const vec& other) const
    {
        return x == other.x && y == other.y;
    }
};


struct vec3
{
    float x;
    float y;
    float z;

    vec3 operator+(const vec3& other) const
    {
        return {
            x + other.x,
            y + other.y,
            z + other.z
        };
    }

    vec3 operator-(const vec3& other) const
    {
        return {
            x - other.x,
            y - other.y,
            z - other.z
        };
    }

    vec3 operator*(float s) const
    {
        return {
            s * x,
            s * y,
            s * z
        };
    }

    vec3 operator/(float s) const
    {
        return {
            x / s,
            y / s,
            z / s
        };
    }

    vec3& operator+=(const vec3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;

        return *this;
    }

    vec3& operator-=(const vec3& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;

        return *this;
    }

    vec3& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;

        return *this;
    }

    bool operator==(const vec3& other) const
    {
        return (
            x == other.x &&
            y == other.y &&
            z == other.z
        );
    }

    float magnitude() const
    {
        return sqrt(
            pow(x, 2) +
            pow(y, 2) +
            pow(z, 2)
        );
    }

    vec3 normalized() const
    {
        float m = magnitude();

        if(m != 0)
        {
            return *this / m;
        }

        return {0, 0, 0};
    }

    float dot(const vec3& other) const
    {
        return {
            x * other.x +
            y * other.y +
            z * other.z
        };
    }

    vec3 cross(const vec3& other) const
    {
        return {
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        };
    }
};


struct vec4
{
    float x;
    float y;
    float z;
    float w;
};


// =============================================================================
// Geometry / Mesh Types
// =============================================================================

struct triangle3D
{
    vec3 a;
    vec3 b;
    vec3 c;
};


struct triangleIndex
{
    int a;
    int b;
    int c;
};


struct triangleNormalIndex
{
    int a;
    int b;
    int c;
};


struct mesh
{
    // Actual triangle positions used for rendering.
    vector<triangle3D> triangles;

    // Original OBJ vertex positions.
    vector<vec3> vertices;

    // Original vertex indices belonging to each generated triangle.
    vector<triangleIndex> triangleIndices;

    // Generated smooth normal belonging to each original vertex.
    vector<vec3> vertexNormals;

    // Normals explicitly supplied by OBJ "vn" lines.
    vector<vec3> objNormals;

    // OBJ normal indices belonging to each generated triangle.
    vector<triangleNormalIndex> triangleNormalIndices;
};


// =============================================================================
// Matrix Types
// =============================================================================

struct mat4
{
    float m[4][4];

    vec4 multiply(const vec4& v) const
    {
        vec4 V{};

        V.x =
            m[0][0] * v.x +
            m[0][1] * v.y +
            m[0][2] * v.z +
            m[0][3] * v.w;

        V.y =
            m[1][0] * v.x +
            m[1][1] * v.y +
            m[1][2] * v.z +
            m[1][3] * v.w;

        V.z =
            m[2][0] * v.x +
            m[2][1] * v.y +
            m[2][2] * v.z +
            m[2][3] * v.w;

        V.w =
            m[3][0] * v.x +
            m[3][1] * v.y +
            m[3][2] * v.z +
            m[3][3] * v.w;

        return V;
    }

    mat4 multiply(const mat4& other) const
    {
        mat4 mult{};

        for(int i = 0; i < 4; ++i)
        {
            for(int j = 0; j < 4; ++j)
            {
                for(int k = 0; k < 4; ++k)
                {
                    mult.m[i][j] +=
                        m[i][k] * other.m[k][j];
                }
            }
        }

        return mult;
    }
};


// =============================================================================
// Matrix Construction
// =============================================================================

mat4 translation(float tx, float ty, float tz)
{
    mat4 T{};

    T.m[0][0] = 1;
    T.m[1][1] = 1;
    T.m[2][2] = 1;
    T.m[3][3] = 1;

    T.m[0][3] = tx;
    T.m[1][3] = ty;
    T.m[2][3] = tz;

    return T;
}


mat4 rotationY4(float angle)
{
    constexpr float PI = 3.14159265358979323846f;

    float radians = angle * PI / 180.0f;

    return {
        {
            { cos(radians), 0, sin(radians), 0 },
            { 0,            1, 0,            0 },
            {-sin(radians), 0, cos(radians), 0 },
            { 0,            0, 0,            1 }
        }
    };
}


mat4 rotationX4(float angle)
{
    constexpr float PI = 3.14159265358979323846f;

    float radians = angle * PI / 180.0f;

    return {
        {
            {1, 0,             0,              0},
            {0, cos(radians), -sin(radians),   0},
            {0, sin(radians),  cos(radians),   0},
            {0, 0,             0,              1}
        }
    };
}


mat4 perspective(
    float fovDegrees,
    float aspect,
    float nearPlane,
    float farPlane
)
{
    mat4 P{};

    constexpr float PI = 3.14159265358979323846f;

    float radians =
        fovDegrees * PI / 180.0f;

    float f =
        1.0f / tan(radians / 2.0f);

    P.m[0][0] = f / aspect;
    P.m[1][1] = f;

    P.m[2][2] =
        farPlane / (farPlane - nearPlane);

    P.m[2][3] =
        -(farPlane * nearPlane) /
        (farPlane - nearPlane);

    P.m[3][2] = 1.0f;

    return P;
}


// =============================================================================
// Framebuffer Utilities
// =============================================================================

void putPixel(
    uint32_t* v,
    const int& w,
    const int& h,
    const int& x,
    const int& y,
    const uint32_t& color
)
{
    if(
        x >= 0 &&
        y >= 0 &&
        x < w &&
        y < h
    )
    {
        v[x + y * w] = color;
    }
    else
    {
        cout << "Invalid index" << endl;
    }
}


// =============================================================================
// Line Clipping / Drawing
// =============================================================================

bool insideScreen(
    const vec& p,
    int w,
    int h
)
{
    int x = round(p.x);
    int y = round(p.y);

    return (
        0 <= x &&
        x < w &&
        0 <= y &&
        y < h
    );
}


bool clipLine(
    vec& a,
    vec& b,
    int w,
    int h
)
{
    if(
        insideScreen(a, w, h) &&
        insideScreen(b, w, h)
    )
    {
        return true;
    }

    if(
        a.x == b.x &&
        (a.x < 0 || a.x >= w)
    )
    {
        return false;
    }

    if(
        a.x == b.x &&
        a.y >= h &&
        (b.y < h && b.y >= 0)
    )
    {
        a.y = h - 1;
        return true;
    }

    if(
        a.x == b.x &&
        a.y < 0 &&
        b.y >= h
    )
    {
        a.y = 0;
        b.y = h - 1;

        return true;
    }

    if(
        a.x == b.x &&
        b.y < 0 &&
        a.y >= h
    )
    {
        b.y = 0;
        a.y = h - 1;

        return true;
    }

    if(
        a.x == b.x &&
        a.y < 0 &&
        (b.y < h && b.y >= 0)
    )
    {
        a.y = 0;
        return true;
    }

    if(
        a.x == b.x &&
        b.y >= h &&
        (a.y < h && a.y >= 0)
    )
    {
        b.y = h - 1;
        return true;
    }

    if(
        a.x == b.x &&
        b.y < 0 &&
        (a.y < h && a.y >= 0)
    )
    {
        b.y = 0;
        return true;
    }

    if(
        a.y == b.y &&
        (a.y < 0 || a.y >= h)
    )
    {
        return false;
    }

    if(
        a.y == b.y &&
        a.x < 0 &&
        b.x >= w
    )
    {
        a.x = 0;
        b.x = w - 1;

        return true;
    }

    if(
        a.y == b.y &&
        a.x >= w &&
        b.x < 0
    )
    {
        b.x = 0;
        a.x = w - 1;

        return true;
    }

    if(
        insideScreen(a, w, h) &&
        !insideScreen(b, w, h)
    )
    {
        float m =
            (b.y - a.y) /
            (b.x - a.x);

        float yint =
            a.y - m * a.x;

        if(b.x < 0)
        {
            b.x = 0;
            b.y = yint;
        }

        if(b.x >= w)
        {
            b.x = w - 1;
            b.y = m * (w - 1) + yint;
        }

        if(b.y < 0)
        {
            b.x = -yint / m;
            b.y = 0;
        }

        if(b.y >= h)
        {
            b.x = ((h - 1) - yint) / m;
            b.y = h - 1;
        }

        return true;
    }

    if(
        !insideScreen(a, w, h) &&
        insideScreen(b, w, h)
    )
    {
        float m =
            (b.y - a.y) /
            (b.x - a.x);

        float yint =
            a.y - m * a.x;

        if(a.x < 0)
        {
            a.x = 0;
            a.y = yint;
        }

        if(a.x >= w)
        {
            a.x = w - 1;
            a.y = m * (w - 1) + yint;
        }

        if(a.y < 0)
        {
            a.x = -yint / m;
            a.y = 0;
        }

        if(a.y >= h)
        {
            a.x = ((h - 1) - yint) / m;
            a.y = h - 1;
        }

        return true;
    }

    if(
        !insideScreen(a, w, h) &&
        !insideScreen(b, w, h)
    )
    {
        if(a.x < 0 && b.x < 0)
        {
            return false;
        }

        if(a.x >= w && b.x >= w)
        {
            return false;
        }

        if(a.y < 0 && b.y < 0)
        {
            return false;
        }

        if(a.y >= h && b.y >= h)
        {
            return false;
        }

        float m =
            (b.y - a.y) /
            (b.x - a.x);

        float yint =
            a.y - m * a.x;

        if(a.x < 0)
        {
            a.x = 0;
            a.y = yint;
        }

        if(a.x >= w)
        {
            a.x = w - 1;
            a.y = m * (w - 1) + yint;
        }

        if(a.y < 0)
        {
            a.x = -yint / m;
            a.y = 0;
        }

        if(a.y >= h)
        {
            a.x = ((h - 1) - yint) / m;
            a.y = h - 1;
        }

        if(b.x < 0)
        {
            b.x = 0;
            b.y = yint;
        }

        if(b.x >= w)
        {
            b.x = w - 1;
            b.y = m * (w - 1) + yint;
        }

        if(b.y < 0)
        {
            b.x = -yint / m;
            b.y = 0;
        }

        if(b.y >= h)
        {
            b.x = ((h - 1) - yint) / m;
            b.y = h - 1;
        }

        return true;
    }

    return false;
}


void drawLine(
    uint32_t* v,
    const int& w,
    const int& h,
    const vec& a,
    const vec& b,
    const uint32_t& color
)
{
    vec aClip = a;
    vec bClip = b;

    if(clipLine(aClip, bClip, w, h))
    {
        if(!(aClip == bClip))
        {
            vec d =
                bClip - aClip;

            float s =
                max(abs(d.x), abs(d.y));

            vec step =
                d / s;

            vec c =
                aClip;

            for(int i = 0; i <= s; ++i)
            {
                putPixel(
                    v,
                    w,
                    h,
                    round(c.x),
                    round(c.y),
                    color
                );
            }

            c += step;
        }
        else
        {
            putPixel(
                v,
                w,
                h,
                round(aClip.x),
                round(aClip.y),
                color
            );
        }
    }
    else
    {
        cout << "Line clipped out" << endl;
    }
}


// =============================================================================
// Triangle Rasterization
// =============================================================================

float edge(
    const vec& a,
    const vec& b,
    const vec& p
)
{
    vec ap =
        p - a;

    vec ab =
        b - a;

    return
        ab.x * ap.y -
        ab.y * ap.x;
}


bool insideTriangle(
    const vec& a,
    const vec& b,
    const vec& c,
    const vec& p
)
{
    float A =
        edge(a, b, p);

    float B =
        edge(b, c, p);

    float C =
        edge(c, a, p);

    bool hasNeg =
        (A < 0) ||
        (B < 0) ||
        (C < 0);

    bool hasPos =
        (A > 0) ||
        (B > 0) ||
        (C > 0);

    return !(hasNeg && hasPos);
}


float* minMax(
    const int& w,
    const int& h,
    const vec& a,
    const vec& b,
    const vec& c
)
{
    float arrX[3] =
    {
        a.x,
        b.x,
        c.x
    };

    float minX =
        arrX[0];

    for(int i = 1; i < 3; ++i)
    {
        if(minX > arrX[i])
        {
            minX = arrX[i];
        }
    }

    float maxX =
        arrX[0];

    for(int i = 1; i < 3; ++i)
    {
        if(maxX < arrX[i])
        {
            maxX = arrX[i];
        }
    }

    float arrY[3] =
    {
        a.y,
        b.y,
        c.y
    };

    float minY =
        arrY[0];

    for(int i = 1; i < 3; ++i)
    {
        if(minY > arrY[i])
        {
            minY = arrY[i];
        }
    }

    float maxY =
        arrY[0];

    for(int i = 1; i < 3; ++i)
    {
        if(maxY < arrY[i])
        {
            maxY = arrY[i];
        }
    }

    minX =
        max(minX, 0.0f);

    minY =
        max(minY, 0.0f);

    maxX =
        min(
            maxX,
            static_cast<float>(w - 1)
        );

    maxY =
        min(
            maxY,
            static_cast<float>(h - 1)
        );

    float* minMax =
        new float[4]
        {
            minX,
            minY,
            maxX,
            maxY
        };

    return minMax;
}


void fillTriangle(
    uint32_t* v,
    float* depthBuffer,
    int w,
    int h,
    const vec& a,
    const vec& b,
    const vec& c,
    const float& aD,
    const float& bD,
    const float& cD,
    const vec3& nA,
    const vec3& nB,
    const vec3& nC,
    const vec3& lightDir
)
{
    float* arr =
        minMax(
            w,
            h,
            a,
            b,
            c
        );

    int xMin =
        static_cast<int>(arr[0]);

    int xMax =
        static_cast<int>(arr[2]);

    int yMin =
        static_cast<int>(arr[1]);

    int yMax =
        static_cast<int>(arr[3]);

    float val[4];

    for(int y = yMin; y <= yMax; ++y)
    {
        for(int x = xMin; x <= xMax; ++x)
        {
            vec veccy
            {
                static_cast<float>(x),
                static_cast<float>(y)
            };

            vec ap =
                veccy - a;

            vec ab =
                b - a;

            vec bp =
                veccy - b;

            vec bc =
                c - b;

            vec cp =
                veccy - c;

            vec ca =
                a - c;

            vec abFull =
                b - a;

            vec acFull =
                c - a;

            val[0] =
                abs(
                    ap.x * ab.y -
                    ap.y * ab.x
                ) / 2.0f;

            val[1] =
                abs(
                    bp.x * bc.y -
                    bp.y * bc.x
                ) / 2.0f;

            val[2] =
                abs(
                    cp.x * ca.y -
                    cp.y * ca.x
                ) / 2.0f;

            val[3] =
                abs(
                    abFull.x * acFull.y -
                    abFull.y * acFull.x
                ) / 2.0f;

            val[0] =
                val[0] / val[3];

            val[1] =
                val[1] / val[3];

            val[2] =
                val[2] / val[3];

            float depth =
                val[1] * aD +
                val[2] * bD +
                val[0] * cD;

            int index =
                x + y * w;

            vec3 pixelNormal =
                (
                    nA * val[1] +
                    nB * val[2] +
                    nC * val[0]
                ).normalized();

            float brightness =
                pixelNormal.dot(lightDir);

            if(brightness < 0.0f)
            {
                brightness = 0.0f;
            }

            float ambient =
                0.2f;

            brightness =
                ambient +
                brightness *
                (1.0f - ambient);

            uint8_t shade =
                static_cast<uint8_t>(
                    brightness * 255.0f
                );

            uint32_t pixelColor =
                (
                    static_cast<uint32_t>(shade)
                    << 24
                ) |
                0x000000FF;

            if(
                insideTriangle(
                    a,
                    b,
                    c,
                    veccy
                ) &&
                depth < depthBuffer[index]
            )
            {
                depthBuffer[index] =
                    depth;

                putPixel(
                    v,
                    w,
                    h,
                    x,
                    y,
                    pixelColor
                );
            }
        }
    }

    delete[] arr;
}


// =============================================================================
// OBJ Loading
// =============================================================================

mesh loadOBJ(const string& filename)
{
    ifstream file(filename);

    string line;

    mesh loadedMesh;

    if(!file.is_open())
    {
        cout
            << "Failed to open: "
            << filename
            << endl;
    }
    else
    {
        while(getline(file, line))
        {
            // -------------------------------------------------------------
            // Vertex Position
            // -------------------------------------------------------------

            if(
                line.size() > 1 &&
                line[0] == 'v' &&
                line[1] == ' '
            )
            {
                stringstream ss(line);

                char type;

                float x;
                float y;
                float z;

                ss >> type >> x >> y >> z;

                vec3 v
                {
                    x,
                    y,
                    z
                };

                loadedMesh.vertices.push_back(v);

                loadedMesh.vertexNormals.push_back(
                    {0, 0, 0}
                );
            }

            // -------------------------------------------------------------
            // OBJ Normal
            // -------------------------------------------------------------

            if(
                line.size() > 2 &&
                line[0] == 'v' &&
                line[1] == 'n' &&
                line[2] == ' '
            )
            {
                stringstream ss(line);

                string type;

                float x;
                float y;
                float z;

                ss >> type >> x >> y >> z;

                vec3 normal
                {
                    x,
                    y,
                    z
                };

                loadedMesh.objNormals.push_back(
                    normal
                );
            }

            // -------------------------------------------------------------
            // Face
            // -------------------------------------------------------------

            if(
                line.size() > 1 &&
                line[0] == 'f' &&
                line[1] == ' '
            )
            {
                stringstream ss(line);

                char type;
                string s;

                vector<int> v{};
                vector<int> no{};

                ss >> type;

                while(ss >> s)
                {
                    try
                    {
                        int val =
                            stoi(
                                s.substr(
                                    0,
                                    s.find('/')
                                )
                            );

                        v.push_back(val);
                    }
                    catch(const std::invalid_argument&)
                    {
                        break;
                    }
                    catch(const std::out_of_range&)
                    {
                        break;
                    }

                    try
                    {
                        size_t firstSlash =
                            s.find('/');

                        size_t lastSlash =
                            s.rfind('/');

                        if(
                            firstSlash != string::npos &&
                            lastSlash != string::npos &&
                            lastSlash != firstSlash
                        )
                        {
                            int normalIndex =
                                stoi(
                                    s.substr(
                                        lastSlash + 1
                                    )
                                );

                            no.push_back(
                                normalIndex
                            );
                        }
                    }
                    catch(const std::invalid_argument&)
                    {
                        break;
                    }
                    catch(const std::out_of_range&)
                    {
                        break;
                    }
                }

                if(v.size() < 3)
                {
                    continue;
                }

                bool validFace =
                    true;

                for(int index : v)
                {
                    if(
                        index < 1 ||
                        index >
                        static_cast<int>(
                            loadedMesh.vertices.size()
                        )
                    )
                    {
                        validFace =
                            false;

                        break;
                    }
                }

                if(!validFace)
                {
                    continue;
                }

                int a;
                int b;
                int c;

                // Triangle fan.
                for(
                    size_t j = 0;
                    j < v.size() - 2;
                    ++j
                )
                {
                    a =
                        v[0] - 1;

                    b =
                        v[j + 1] - 1;

                    c =
                        v[j + 2] - 1;

                    triangle3D t
                    {
                        loadedMesh.vertices[a],
                        loadedMesh.vertices[b],
                        loadedMesh.vertices[c]
                    };

                    loadedMesh.triangles.push_back(
                        t
                    );

                    triangleIndex tI
                    {
                        a,
                        b,
                        c
                    };

                    loadedMesh.triangleIndices.push_back(
                        tI
                    );

                    vec3 AB =
                        loadedMesh.vertices[b] -
                        loadedMesh.vertices[a];

                    vec3 AC =
                        loadedMesh.vertices[c] -
                        loadedMesh.vertices[a];

                    vec3 n =
                        AB.cross(AC);

                    loadedMesh.vertexNormals[a] += n;
                    loadedMesh.vertexNormals[b] += n;
                    loadedMesh.vertexNormals[c] += n;

                    if(no.size() == v.size())
                    {
                        int na =
                            no[0] - 1;

                        int nb =
                            no[j + 1] - 1;

                        int nc =
                            no[j + 2] - 1;

                        triangleNormalIndex tNI
                        {
                            na,
                            nb,
                            nc
                        };

                        loadedMesh
                            .triangleNormalIndices
                            .push_back(tNI);
                    }
                }
            }
        }
    }

    // Normalize generated vertex normals after all face normals have
    // been accumulated.

    for(
        size_t i = 0;
        i < loadedMesh.vertexNormals.size();
        ++i
    )
    {
        loadedMesh.vertexNormals[i] =
            loadedMesh.vertexNormals[i]
                .normalized();
    }

    return loadedMesh;
}


// =============================================================================
// Application Entry Point
// =============================================================================

int main(int argc, char* argv[])
{
    if(SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Window* win =
            nullptr;

        int width =
            800;

        int height =
            600;

        vector<uint32_t> frameBuffer(
            width * height
        );

        vector<float> depthBuffer(
            width * height
        );

        bool stop =
            false;

        win = SDL_CreateWindow(
            "U-ha-ha-ha",
            width,
            height,
            0x00000020
        );

        if(win)
        {
            SDL_Renderer* renderer =
                SDL_CreateRenderer(
                    win,
                    nullptr
                );

            if(renderer)
            {
                SDL_Texture* texture =
                    SDL_CreateTexture(
                        renderer,
                        SDL_PIXELFORMAT_RGBA8888,
                        SDL_TEXTUREACCESS_STREAMING,
                        width,
                        height
                    );

                if(texture)
                {
                    mesh cube =
                        loadOBJ(
                            "src/model.obj"
                        );

                    float angle =
                        45.0f;

                    while(!stop)
                    {
                        // -------------------------------------------------
                        // Clear buffers
                        // -------------------------------------------------

                        fill(
                            frameBuffer.begin(),
                            frameBuffer.end(),
                            0x000000FF
                        );

                        fill(
                            depthBuffer.begin(),
                            depthBuffer.end(),
                            numeric_limits<float>
                                ::infinity()
                        );

                        // -------------------------------------------------
                        // SDL events
                        // -------------------------------------------------

                        SDL_Event event;

                        while(SDL_PollEvent(&event))
                        {
                            switch(event.type)
                            {
                                case SDL_EVENT_QUIT:
                                    stop = true;
                                    break;

                                case SDL_EVENT_KEY_DOWN:

                                    if(
                                        event.key.key ==
                                        SDLK_ESCAPE
                                    )
                                    {
                                        stop = true;
                                    }

                                    break;
                            }
                        }

                        // -------------------------------------------------
                        // Model matrix
                        // -------------------------------------------------

                        mat4 rX =
                            rotationX4(-10.0f);

                        mat4 rY =
                            rotationY4(angle);

                        mat4 rotation =
                            rY.multiply(rX);

                        mat4 T =
                            translation(
                                0.0f,
                                0.0f,
                                4.0f
                            );

                        mat4 model =
                            T.multiply(rotation);

                        // -------------------------------------------------
                        // View matrix
                        // -------------------------------------------------

                        vec3 cameraPos
                        {
                            0.0f,
                            0.0f,
                            0.0f
                        };

                        float cameraYaw =
                            0.0f;

                        float cameraPitch =
                            0.0f;

                        mat4 viewTranslation =
                            translation(
                                -cameraPos.x,
                                -cameraPos.y,
                                -cameraPos.z
                            );

                        mat4 viewRotationY =
                            rotationY4(
                                -cameraYaw
                            );

                        mat4 viewRotationX =
                            rotationX4(
                                -cameraPitch
                            );

                        mat4 view =
                            viewRotationX
                                .multiply(
                                    viewRotationY
                                )
                                .multiply(
                                    viewTranslation
                                );

                        // -------------------------------------------------
                        // Projection matrix
                        // -------------------------------------------------

                        mat4 projection =
                            perspective(
                                90.0f,
                                static_cast<float>(width) /
                                static_cast<float>(height),
                                0.1f,
                                100.0f
                            );

                        // -------------------------------------------------
                        // Lighting
                        // -------------------------------------------------

                        vec3 lightDir
                        {
                            -1.0f,
                            -1.0f,
                            -1.0f
                        };

                        lightDir =
                            lightDir.normalized();

                        // Use authored OBJ normals only when every triangle
                        // has a corresponding normal-index mapping.

                        bool useOBJNormals =
                            !cube.objNormals.empty() &&
                            cube.triangleNormalIndices.size() ==
                            cube.triangles.size();

                        // -------------------------------------------------
                        // Render triangles
                        // -------------------------------------------------

                        for(
                            size_t i = 0;
                            i < cube.triangles.size();
                            ++i
                        )
                        {
                            const triangle3D& tri =
                                cube.triangles[i];

                            // ---------------------------------------------
                            // Select triangle normals
                            // ---------------------------------------------

                            vec3 normalA;
                            vec3 normalB;
                            vec3 normalC;

                            if(useOBJNormals)
                            {
                                triangleNormalIndex nIds =
                                    cube.triangleNormalIndices[i];

                                normalA =
                                    cube.objNormals[nIds.a];

                                normalB =
                                    cube.objNormals[nIds.b];

                                normalC =
                                    cube.objNormals[nIds.c];
                            }
                            else
                            {
                                triangleIndex ids =
                                    cube.triangleIndices[i];

                                normalA =
                                    cube.vertexNormals[ids.a];

                                normalB =
                                    cube.vertexNormals[ids.b];

                                normalC =
                                    cube.vertexNormals[ids.c];
                            }

                            // ---------------------------------------------
                            // Normal vectors -> vec4
                            // w = 0 prevents translation.
                            // ---------------------------------------------

                            vec4 normalA4
                            {
                                normalA.x,
                                normalA.y,
                                normalA.z,
                                0.0f
                            };

                            vec4 normalB4
                            {
                                normalB.x,
                                normalB.y,
                                normalB.z,
                                0.0f
                            };

                            vec4 normalC4
                            {
                                normalC.x,
                                normalC.y,
                                normalC.z,
                                0.0f
                            };

                            // ---------------------------------------------
                            // Triangle positions -> vec4
                            // w = 1 allows translation.
                            // ---------------------------------------------

                            vec4 A4
                            {
                                tri.a.x,
                                tri.a.y,
                                tri.a.z,
                                1.0f
                            };

                            vec4 B4
                            {
                                tri.b.x,
                                tri.b.y,
                                tri.b.z,
                                1.0f
                            };

                            vec4 C4
                            {
                                tri.c.x,
                                tri.c.y,
                                tri.c.z,
                                1.0f
                            };

                            // ---------------------------------------------
                            // Position: model -> view
                            // ---------------------------------------------

                            vec4 At =
                                model.multiply(A4);

                            vec4 Bt =
                                model.multiply(B4);

                            vec4 Ct =
                                model.multiply(C4);

                            vec4 Av =
                                view.multiply(At);

                            vec4 Bv =
                                view.multiply(Bt);

                            vec4 Cv =
                                view.multiply(Ct);

                            // ---------------------------------------------
                            // Normal: model -> view
                            // ---------------------------------------------

                            vec4 normalAt =
                                model.multiply(normalA4);

                            vec4 normalBt =
                                model.multiply(normalB4);

                            vec4 normalCt =
                                model.multiply(normalC4);

                            vec4 normalAv =
                                view.multiply(normalAt);

                            vec4 normalBv =
                                view.multiply(normalBt);

                            vec4 normalCv =
                                view.multiply(normalCt);

                            vec3 normalAView
                            {
                                normalAv.x,
                                normalAv.y,
                                normalAv.z
                            };

                            vec3 normalBView
                            {
                                normalBv.x,
                                normalBv.y,
                                normalBv.z
                            };

                            vec3 normalCView
                            {
                                normalCv.x,
                                normalCv.y,
                                normalCv.z
                            };

                            normalAView =
                                normalAView.normalized();

                            normalBView =
                                normalBView.normalized();

                            normalCView =
                                normalCView.normalized();

                            // ---------------------------------------------
                            // Projection
                            // ---------------------------------------------

                            vec4 Ap =
                                projection.multiply(Av);

                            vec4 Bp =
                                projection.multiply(Bv);

                            vec4 Cp =
                                projection.multiply(Cv);

                            Ap.x /= Ap.w;
                            Ap.y /= Ap.w;
                            Ap.z /= Ap.w;

                            Bp.x /= Bp.w;
                            Bp.y /= Bp.w;
                            Bp.z /= Bp.w;

                            Cp.x /= Cp.w;
                            Cp.y /= Cp.w;
                            Cp.z /= Cp.w;

                            // ---------------------------------------------
                            // NDC -> Screen coordinates
                            // ---------------------------------------------

                            vec A
                            {
                                Ap.x * width / 2.0f +
                                    width / 2.0f,

                                height / 2.0f -
                                    Ap.y * height / 2.0f
                            };

                            vec B
                            {
                                Bp.x * width / 2.0f +
                                    width / 2.0f,

                                height / 2.0f -
                                    Bp.y * height / 2.0f
                            };

                            vec C
                            {
                                Cp.x * width / 2.0f +
                                    width / 2.0f,

                                height / 2.0f -
                                    Cp.y * height / 2.0f
                            };

                            // ---------------------------------------------
                            // View-space geometry for back-face culling
                            // ---------------------------------------------

                            vec3 Aview
                            {
                                Av.x,
                                Av.y,
                                Av.z
                            };

                            vec3 Bview
                            {
                                Bv.x,
                                Bv.y,
                                Bv.z
                            };

                            vec3 Cview
                            {
                                Cv.x,
                                Cv.y,
                                Cv.z
                            };

                            vec3 AB =
                                Bview - Aview;

                            vec3 AC =
                                Cview - Aview;

                            vec3 faceNormal =
                                AB.cross(AC);

                            vec3 cameraOrigin
                            {
                                0.0f,
                                0.0f,
                                0.0f
                            };

                            vec3 toCamera =
                                cameraOrigin -
                                Aview;

                            float facing =
                                faceNormal.dot(
                                    toCamera
                                );

                            // ---------------------------------------------
                            // Rasterize visible triangle
                            // ---------------------------------------------

                            if(facing > 0)
                            {
                                fillTriangle(
                                    frameBuffer.data(),
                                    depthBuffer.data(),
                                    width,
                                    height,
                                    A,
                                    B,
                                    C,
                                    Ap.z,
                                    Bp.z,
                                    Cp.z,
                                    normalAView,
                                    normalBView,
                                    normalCView,
                                    lightDir
                                );
                            }
                        }

                        // -------------------------------------------------
                        // Present framebuffer
                        // -------------------------------------------------

                        SDL_UpdateTexture(
                            texture,
                            nullptr,
                            frameBuffer.data(),
                            width *
                            sizeof(uint32_t)
                        );

                        SDL_RenderTexture(
                            renderer,
                            texture,
                            nullptr,
                            nullptr
                        );

                        SDL_RenderPresent(
                            renderer
                        );

                        angle += 0.5f;
                    }

                    SDL_DestroyTexture(
                        texture
                    );
                }

                SDL_DestroyRenderer(
                    renderer
                );
            }

            SDL_DestroyWindow(
                win
            );
        }
        else
        {
            cout
                << SDL_GetError()
                << endl;
        }
    }

    SDL_Quit();

    return 0;
}