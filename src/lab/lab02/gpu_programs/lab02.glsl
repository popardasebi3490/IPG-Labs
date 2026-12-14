float ComputeTriangleArea(vec2 v1, vec2 v2, vec2 v3)
{
    // TODO(student): Ex. 1
    vec2 v1v2 = v2 - v1;
    vec2 v1v3 = v3 - v1;

    float a_paralelogram = v1v2.x * v1v3.y - v1v2.y * v1v3.x; // det
    float a_triangle = 0.5f * abs(a_paralelogram);

    return a_triangle;
}

bool CheckPointInsideBoundingBox(
    vec2 point,
    Vertex v1,
    Vertex v2,
    Vertex v3)
{
    // TODO(student): Ex. 1
    float minX = min(v1.position.x, min(v2.position.x, v3.position.x));
    float maxX = max(v1.position.x, max(v2.position.x, v3.position.x));

    float minY = min(v1.position.y, min(v2.position.y, v3.position.y));
    float maxY = max(v1.position.y, max(v2.position.y, v3.position.y));

    if(point.x >= minX && point.x <= maxX){
        if(point.y >= minY && point.y <= maxY){
            return true;
        }
    }
        
    return false;
}

bool CheckPointInsideTriangle(
    vec2 point,
    Vertex v1,
    Vertex v2,
    Vertex v3)
{
    const float EPSILON = 5.0f;

    // TODO(student): Ex. 1
    if(!CheckPointInsideBoundingBox(point, v1, v2, v3)) return false;

    float v1v2v3_area = ComputeTriangleArea(v1.position.xy, v2.position.xy, v3.position.xy);
    float vv1v2_area = ComputeTriangleArea(point, v1.position.xy, v2.position.xy);
    float vv2v3_area = ComputeTriangleArea(point, v2.position.xy, v3.position.xy);
    float vv3v1_area = ComputeTriangleArea(point, v3.position.xy, v1.position.xy);

    if (abs(v1v2v3_area - (vv1v2_area + vv2v3_area + vv3v1_area)) < EPSILON) 
    {
        return true;
    }
    
    return false;
}

vec3 ComputePixelColor(
    vec2 point,
    Vertex v1,
    Vertex v2,
    Vertex v3)
{
    // TODO(student): Ex. 2
    vec3 color = vec3(0.0, 0.0, 0.0);

    if (CheckPointInsideTriangle(point, v1, v2, v3))
    {
        float v1v2v3_area = ComputeTriangleArea(v1.position.xy, v2.position.xy, v3.position.xy);
        float vv1v2_area = ComputeTriangleArea(point, v1.position.xy, v2.position.xy);
        float vv2v3_area = ComputeTriangleArea(point, v2.position.xy, v3.position.xy);
        float vv3v1_area = ComputeTriangleArea(point, v3.position.xy, v1.position.xy);

        float w1 =  vv2v3_area / v1v2v3_area;
        float w2 =  vv3v1_area / v1v2v3_area;
        float w3 =  vv1v2_area / v1v2v3_area;

        color = w1 * v1.color + w2 * v2.color + w3 * v3.color;
    }

    return color;
}

float ComputePixelDepth(
    vec2 point,
    Vertex v1,
    Vertex v2,
    Vertex v3)
{
    // TODO(student): Ex. 3
    float depth = 1;

    if (CheckPointInsideTriangle(point, v1, v2, v3))
    {
        float v1v2v3_area = ComputeTriangleArea(v1.position.xy, v2.position.xy, v3.position.xy);
        float vv1v2_area = ComputeTriangleArea(point, v1.position.xy, v2.position.xy);
        float vv2v3_area = ComputeTriangleArea(point, v2.position.xy, v3.position.xy);
        float vv3v1_area = ComputeTriangleArea(point, v3.position.xy, v1.position.xy);

        float w1 =  vv2v3_area / v1v2v3_area;
        float w2 =  vv3v1_area / v1v2v3_area;
        float w3 =  vv1v2_area / v1v2v3_area;

        depth = w1 * v1.position.z + w2 * v2.position.z + w3 * v3.position.z;
    }

    return depth;
}

Pixel RasterizeTriangle(
    uvec2 pixel_coord,
    Vertex v1,
    Vertex v2,
    Vertex v3)
{
    Pixel pixel = Pixel(vec3(0.0f), 1.0f, false);

    vec2 point = PixelCenter(pixel_coord);

    // TODO(student): Ex. 1 - Is the center of the pixel inside the triangle?
    pixel.inside_triangle = CheckPointInsideTriangle(point, v1, v2, v3);

    // TODO(student): Ex. 2 - The color of the pixel
    pixel.color = ComputePixelColor(point, v1, v2, v3);

    // TODO(student): Ex. 3 - The depth of the pixel
    pixel.depth = ComputePixelDepth(point, v1, v2, v3);

    return pixel;
}
