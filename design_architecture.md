# Technical Architecture Document: 3D Object Viewer (macOS)

## 1. Introduction

This document outlines the technical architecture for a C++ desktop application designed to display pre-loaded basic 3D objects on macOS. It covers the technology stack, component breakdown, data storage (if needed), API specifications, and security considerations.

## 2. Requirements Summary

*   **Core Functionality:** Display pre-loaded basic 3D objects (e.g., cube, sphere, cone, cylinder).
*   **Platform:** macOS
*   **Language:** C++
*   **Persistence:** Pre-loaded objects; no dynamic creation or modification initially required.
*   **User Interface:** Native macOS look and feel.
*   **Performance:** Smooth rendering of 3D objects.

## 3. Technology Stack

*   **Programming Language:** C++ (for performance and control)
*   **UI Framework:**
    *   **Option 1: Qt Framework:** Cross-platform framework offering rich UI components, signal/slot mechanism for event handling, and OpenGL integration. Good choice for future cross-platform potential.
    *   **Option 2: Cocoa/Objective-C++:** Native macOS framework. Provides tight integration with the operating system and a native user experience. Requires Objective-C++ for bridging with C++.
*   **3D Graphics API:** OpenGL or Metal
    *   **OpenGL:** Cross-platform, well-established API. Mature ecosystem, but can be verbose.
    *   **Metal:** Apple's native graphics API for macOS and iOS. Offers better performance and lower overhead on Apple hardware. Recommended for optimal performance.
*   **Math Library:** GLM (OpenGL Mathematics) or Eigen.
    *   **GLM:** Header-only library specifically designed for OpenGL. Provides vector, matrix, and quaternion operations.
    *   **Eigen:** More general-purpose C++ template library for linear algebra.
*   **Build System:** CMake (cross-platform build system) or Xcode project.
*   **IDE:** Xcode

**Rationale for Choices:**

*   C++ is chosen for its performance capabilities, which are crucial for rendering 3D graphics smoothly.
*   Metal is the recommended 3D graphics API for macOS as it is optimized for Apple's hardware. If cross-platform support is required later, OpenGL with a compatibility profile should be considered.
*   Qt offers a well-structured approach to UI design and cross-platform capability, however, Cocoa offers tighter integration to the OS. The correct choice will depend on whether cross-platform functionality is a future requirement
*   GLM provides the necessary mathematical functions for 3D graphics calculations.

## 4. System Architecture

The application follows a Model-View-Controller (MVC) architectural pattern, promoting separation of concerns and maintainability.

**4.1 Component Breakdown:**

*   **Model:**
    *   `ObjectData`: Represents a 3D object. Stores vertex data, indices, normals, and material properties.
    *   `Scene`: Manages the collection of `ObjectData` instances in the scene. Handles object loading and scene-level transformations.
*   **View:**
    *   `MainWindow`: Top-level window of the application. Contains the rendering area and UI controls. (Implemented using Qt or Cocoa)
    *   `OpenGLView` or `MetalView`: Renders the scene using OpenGL or Metal. Handles camera transformations, lighting, and rendering pipeline.
*   **Controller:**
    *   `AppController`: Handles application lifecycle events (startup, shutdown). Initializes the scene and connects UI events to model updates.
    *   `InputController`: Manages user input (keyboard, mouse) for camera control and object selection.
*   **Renderer:**
    *   `Renderer`: Abstract base class for rendering implementations.
    *   `OpenGLRenderer`: Implementation of renderer using OpenGL.
    *   `MetalRenderer`: Implementation of renderer using Metal.
*   **Utilities:**
    *   `ShaderManager`: Manages the loading, compilation, and linking of shader programs.
    *   `TextureManager`: Loads and manages textures.
    *   `MeshLoader`: Loads 3D object data from files (e.g., OBJ format).  This is used *only* at startup to load the pre-defined meshes.

**4.2 Component Diagram:**

```
+-----------------+       +-----------------+       +-----------------+
|  AppController  |------>|      Scene      |------>|   ObjectData    |
+-----------------+       +-----------------+       +-----------------+
       ^                       ^
       |                       |
+-----------------+       +-----------------+
|   MainWindow    |------>| OpenGLView/MetalView|
+-----------------+       +-----------------+
       ^                       ^
       |                       |
+-----------------+       +-----------------+
| InputController |------>|   Renderer (OpenGL/Metal)  |
+-----------------+       +-----------------+
                                ^
                                |
                       +-----------------+
                       |   ShaderManager  |
                       +-----------------+
                       ^
                       |
                +-----------------+
                |   TextureManager |
                +-----------------+

```

**4.3 Data Flow:**

1.  Application starts, `AppController` initializes the `Scene` and `MainWindow`.
2.  `Scene` loads pre-defined `ObjectData` instances using `MeshLoader`.
3.  `MainWindow` creates an `OpenGLView` or `MetalView` for rendering.
4.  `AppController` connects user input events from `MainWindow` to the `InputController`.
5.  `InputController` updates camera parameters based on user input.
6.  `OpenGLView` or `MetalView` renders the scene using the `Renderer`, `ShaderManager`, and `TextureManager`. The `Renderer` uses the `ObjectData` (vertex buffers, etc) from the `Scene`.

## 5. Data Storage

Since the 3D objects are pre-loaded, we don't need a persistent database. The object data will be stored in memory. If the need arises to load more objects after the application has launched, consider using a file format such as OBJ and implementing a `MeshLoader` class.

## 6. API Specifications

This section details the key APIs for inter-component communication.

**6.1. ObjectData API:**

```c++
class ObjectData {
public:
    ObjectData(const std::vector<float>& vertices, const std::vector<unsigned int>& indices, const std::vector<float>& normals);
    ~ObjectData();

    const std::vector<float>& getVertices() const;
    const std::vector<unsigned int>& getIndices() const;
    const std::vector<float>& getNormals() const;

    // Material properties
    struct Material {
        glm::vec3 ambient;
        glm::vec3 diffuse;
        glm::vec3 specular;
        float shininess;
    };
    Material material;

private:
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    std::vector<float> normals;

    GLuint vao; // Vertex Array Object
    GLuint vbo; // Vertex Buffer Object
    GLuint ebo; // Element Buffer Object
    GLuint nbo; // Normal Buffer Object

    void setupMesh();
};
```

**6.2. Scene API:**

```c++
class Scene {
public:
    Scene();
    ~Scene();

    void addObject(ObjectData* object);
    void removeObject(ObjectData* object);
    const std::vector<ObjectData*>& getObjects() const;

private:
    std::vector<ObjectData*> objects;
};
```

**6.3. Renderer API (Abstract Base Class):**

```c++
class Renderer {
public:
    virtual ~Renderer() = default;
    virtual void initialize() = 0;
    virtual void render(const Scene& scene, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix) = 0;
    virtual void setViewportSize(int width, int height) = 0;
};
```

**6.4 OpenGLRenderer API (Implementation of Renderer):**

```c++
class OpenGLRenderer : public Renderer {
public:
    OpenGLRenderer();
    ~OpenGLRenderer() override;

    void initialize() override;
    void render(const Scene& scene, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix) override;
    void setViewportSize(int width, int height) override;

private:
    GLuint shaderProgram;
};
```

**6.5 MetalRenderer API (Implementation of Renderer):**

```c++
// Requires bridging header for Objective-C++ interop
@interface MetalRenderer : NSObject <MTKViewDelegate>

- (nonnull instancetype)initWithMetalKitView:(MTKView *)mtkView;
- (void)drawInMTKView:(nonnull MTKView *)view;
- (void)mtkView:(nonnull MTKView *)view drawableSizeWillChange:(CGSize)size;
- (void)renderScene:(Scene*)scene viewMatrix:(glm::mat4)viewMatrix projectionMatrix:(glm::mat4)projectionMatrix;

@end

```

## 7. Security Considerations

*   **No external data input:** Since the 3D objects are pre-loaded and there's no user input for creating or modifying objects, the risk of code injection or data corruption is minimal.
*   **Resource management:** Ensure proper allocation and deallocation of memory to prevent memory leaks or crashes. Use smart pointers or RAII (Resource Acquisition Is Initialization) techniques to manage resources.
*   **Shader validation:** Validate shader code at runtime to prevent potential issues.
*   **Dependency Management**: Employ a package manager (e.g., vcpkg, conan) to manage third-party libraries.  This ensures consistent versions and helps mitigate dependency-related vulnerabilities.

## 8. Build and Deployment

*   **Build System:** CMake or Xcode project.
*   **Deployment:** Create a macOS application bundle (.app) for easy distribution.
*   **Code Signing:** Sign the application with a valid Apple Developer ID certificate to ensure user trust and prevent tampering.

## 9. Detailed Technical Specifications

### 9.1 Object Loading

The `MeshLoader` class (or equivalent loading mechanism) is responsible for reading the 3D object data from a predefined source (e.g., hardcoded arrays, or files during initialization). This class should populate the `ObjectData` instances with vertex positions, indices, and normals. For simplicity, the OBJ format is sufficient.

### 9.2 Rendering Pipeline

The rendering pipeline involves the following steps:

1.  **Vertex Data:** The `ObjectData` provides vertex data (positions, normals) to the rendering pipeline.
2.  **Vertex Shader:** Transforms the vertex positions from object space to clip space.  Calculates lighting and other visual effects on a per-vertex basis.
3.  **Rasterization:** Converts the transformed vertices into fragments (pixels).
4.  **Fragment Shader:** Calculates the final color of each fragment based on lighting, textures, and material properties.
5.  **Depth Testing:** Determines which fragments are visible and should be rendered.

### 9.3 Camera Control

The `InputController` manages camera movement based on user input (keyboard, mouse). The camera should support:

*   **Translation:** Moving the camera in 3D space.
*   **Rotation:** Rotating the camera around a point of interest.
*   **Zooming:** Adjusting the camera's field of view.

The view matrix is calculated based on the camera's position, orientation, and target. The projection matrix is calculated based on the camera's field of view, aspect ratio, and near/far clipping planes.

### 9.4 Shader Programs

The `ShaderManager` loads, compiles, and links vertex and fragment shaders. The shader programs should implement the following:

*   **Vertex Shader:**
    *   Transform vertex positions to clip space using the model-view-projection matrix.
    *   Calculate normals in world space.
    *   Pass vertex positions, normals, and texture coordinates to the fragment shader.
*   **Fragment Shader:**
    *   Calculate the final color of each fragment based on lighting, textures, and material properties.
    *   Implement different lighting models (e.g., Phong, Blinn-Phong).

### 9.5 UI Implementation (Qt or Cocoa)

*   **Qt:** Use Qt Designer to create the UI layout. Implement the `MainWindow` class using Qt widgets. Connect UI events (e.g., button clicks, slider changes) to slots that update the scene or camera parameters.
*   **Cocoa:** Use Xcode's Interface Builder to design the UI.  Create an `NSWindowController` subclass for the main window and connect UI elements to `IBAction` methods for event handling. Leverage Objective-C++ to bridge the C++ rendering components with the Cocoa UI.

### 9.6 Memory Management

Use smart pointers (e.g., `std::unique_ptr`, `std::shared_ptr`) to manage the lifetime of dynamically allocated objects. This helps prevent memory leaks and ensures that resources are properly released when they are no longer needed.

## 10. Future Considerations

*   **Dynamic Object Loading:** Implement the ability to load 3D objects from files at runtime.
*   **Object Editing:** Add features for modifying object properties (e.g., position, rotation, scale, material).
*   **Animation:** Support animation of 3D objects.
*   **Cross-Platform Support:** Consider using Qt and OpenGL to make the application cross-platform.
*   **GUI Improvements:** Implement a more robust UI.

This document provides a comprehensive technical architecture for the 3D object viewer application. The development team should use this document as a guide for implementing the application. Choose Metal for the Renderer if performance is most critical; Choose Qt if cross-platform is a possible future requirement.