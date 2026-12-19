#version 460 core

//uniform vec3 viewer_pos;
//uniform float shininess;
uniform bool show_normals;

in vec3 normal;
in vec3 fragment_pos;
in vec3 colour;

out vec4 FragColor; // Fragment shader only requires a single output variable

/*
struct DirLight {
    vec3 direction;

    vec3 colour;

    float ambient;
    float diffuse;
    float specular;
};
uniform DirLight dir_light;
*/

layout (std140) uniform Lighting {
    vec4 dir_colour;     // 16
    vec4 dir_direction;  // 32

    float dir_ambient;   // 36
    float dir_diffuse;   // 40
    float dir_specular;  // 44
    float shininess;     // 48
    vec4 viewer_pos;     // 64
};

void main() {

    if(show_normals) {
        FragColor = vec4(abs(normal), 1.0);
        return;
    }

    // Normalize the vectors that we'll be working with for light calculations
    vec3 n_normal = normalize(normal);
    vec3 n_viwer_direction = normalize(viewer_pos.xyz - fragment_pos); // From fragment to viewer
    vec3 n_light_direction = normalize(dir_direction.xyz);

    // Calculate ambient light
    // --------------------------------
    vec3 ambient = dir_ambient * dir_colour.xyz * colour;

    // Calculate diffuse light
    // --------------------------------
    float diffuse_factor = max(dot(n_light_direction, n_normal), 0.0);
    vec3 diffuse = diffuse_factor * dir_diffuse * dir_colour.xyz * colour;

    // Calculate specular light
    // --------------------------------
    // Using Blinn-Phong, using halfway vector between viewing direction and light direction
    vec3 n_halfway_direction = normalize(n_viwer_direction + n_light_direction);

    float specular_factor = pow(max(dot(n_normal, n_halfway_direction), 0.0), shininess);
    vec3 specular         = specular_factor * dir_specular * dir_colour.xyz * colour;

    FragColor = vec4(ambient + diffuse + specular, 1.0);
};