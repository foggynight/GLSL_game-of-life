#version 330 core

uniform sampler2D texture0;
uniform vec2 resolution;

in vec2 fragTexCoord;

out vec4 fColor;

int getXY(float dx, float dy) {
    float nx = fragTexCoord.x + dx;
    float ny = fragTexCoord.y + dy;
    if (nx < 0.0 || nx >= 1.0
        || ny < 0.0 || ny >= 1.0)
    {
        return 0;
    }
    vec4 color = texture(texture0, vec2(nx, ny));
    return (color.g > 0.1) ? 1 : 0;
}

void main() {
    // Pixel width and height.
    float pw = 1.0 / resolution.x;
    float ph = 1.0 / resolution.y;

    int neighbors = 0;
    neighbors += getXY(-pw, -ph);
    neighbors += getXY(0.0, -ph);
    neighbors += getXY( pw, -ph);
    neighbors += getXY(-pw, 0.0);
    neighbors += getXY( pw, 0.0);
    neighbors += getXY(-pw,  ph);
    neighbors += getXY(0.0,  ph);
    neighbors += getXY( pw,  ph);

    int prev_value = getXY(0, 0);
    if (neighbors == 3 || (prev_value == 1 && neighbors == 2)) {
        fColor = vec4(1, 1, 1, 1);
    } else {
        // Display all dead as black.
        fColor = vec4(0, 0, 0, 1);

        // Display recently dead with color code.
        //if (prev_value == 0) {
        //    fColor = vec4(0, 0, 0, 1);
        //} else if (neighbors < 2) {
        //    fColor = vec4(0, 0, 1, 1);
        //} else {
        //    fColor = vec4(1, 0, 0, 1);
        //}
    }
}
