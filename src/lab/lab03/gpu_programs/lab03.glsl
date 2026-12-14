Vertex TransformVertex(
    Vertex vertex,
    mat3 model,
    mat3 viewport)
{
    // TODO(student): Ex. 1
    float original_z = vertex.position.z;
    vec3 vec_2D = vec3(vertex.position.x, vertex.position.y, 1);
    vec3 transformed = viewport * model * vec_2D;
    
    vertex.position = vec3(transformed.x, transformed.y, original_z);

    return vertex;
}
