        #version 330 core
        layout (location = 0) in vec3 aPos;
        layout (location = 1) in vec3 aNormal;
        layout (location = 2) in vec2 aTexCoords;

        layout (location = 3) in mat4 model;   

        layout (std140) uniform Camera
        {
            mat4 projection;
            mat4 view;
        };

        out VS_OUT
        {
            vec3 FragPos;
            vec3 Normal;
            vec2 TexCoords;            
        } vs_out;

        void main()
        {
            gl_Position = projection * view * model * vec4(aPos, 1.0);

            vs_out.FragPos = vec3(model * vec4(aPos, 1.0));

            // inverse is expensive, okay for small scale but preferrably done on the cpu
            // and sent to the shader via uniform
            vs_out.Normal = mat3(transpose(inverse(model))) * aNormal;
            vs_out.TexCoords = aTexCoords;
        }