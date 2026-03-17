#include"../engine_headers/Shader.h"

std::string get_file_contents(const char* filename)
{
    //std::cout << "Current path is: " << std::filesystem::current_path() << std::endl;
	std::ifstream in(filename, std::ios::binary);
	if (in)
	{
		std::string contents;
		in.seekg(0, std::ios::end);
		contents.resize(in.tellg());
		in.seekg(0, std::ios::beg);
		in.read(&contents[0], contents.size());
		in.close();
		return(contents);
	}
	std::cout << filename << std::endl;
	throw(errno);
}

void Shader::CheckStatus(GLuint shaderID, const char* filename){
    GLint success;
    glGetShaderiv(shaderID, GL_COMPILE_STATUS, &success);

    if (!success) {
        GLint infoLength;
        glGetShaderiv(shaderID, GL_INFO_LOG_LENGTH, &infoLength);
        char* infoLog = new char[infoLength];
        glGetShaderInfoLog(shaderID, infoLength, NULL, infoLog);
        // Print or log the infoLog content to your console or a file
        std::cerr << "Shader compilation error in " << filename << ": " << infoLog << std::endl;
        delete[] infoLog; // Clean up allocated memory
    }
}

Shader::Shader(const char* vertexFile, const char* fragmentFile)
{
	std::string vertexCode = get_file_contents(vertexFile);
	std::string fragmentCode = get_file_contents(fragmentFile);

	const char* vertexSource = vertexCode.c_str();
	const char* fragmentSource = fragmentCode.c_str();

	//create vertex shader based on source code
	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexSource, NULL);
	glCompileShader(vertexShader);
    CheckStatus(vertexShader, vertexFile);

	//create frag shader
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
	glCompileShader(fragmentShader);
    CheckStatus(fragmentShader, fragmentFile);

	//create the shader program and attach shaders
	ID = glCreateProgram();
	glAttachShader(ID, vertexShader);
	glAttachShader(ID, fragmentShader);
	glLinkProgram(ID);

	//delete shader because they've been attach to program
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

void Shader::Activate()
{
	glUseProgram(ID);
}

void Shader::Delete()
{
	glDeleteProgram(ID);
}