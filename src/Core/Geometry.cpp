#include "Geometry.h"

#define TINYGLTF_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "tiny_gltf.h"

std::vector<ObjectGeometry::Triangle> ObjectGeometry::GetGeometryFromGLTFFile(std::string filename)
{

    tinygltf::Model model;
    tinygltf::TinyGLTF loader;

    std::string err;
    std::string warn;

    bool ret = loader.LoadASCIIFromFile(&model, &err, &warn, filename); // ��� .gltf

    std::vector<ObjectGeometry::Triangle> geometryVec;
    for (const auto& mesh : model.meshes) {
        for (const auto& primitive : mesh.primitives) {
            if (primitive.mode != TINYGLTF_MODE_TRIANGLES) {
                continue;
            }
            Attributes attribute;
            attribute.armor = 0;
            attribute.module = ObjectGeometry::Attributes::Module::NotDefined;
            if (mesh.extras.IsObject()) {
                const tinygltf::Value& meshExtras = mesh.extras;
                // Example: Check for a specific key in mesh extras
                Attributes::Type moduleType = Type::Armor;
                std::string moduleTypeStr = TypeToString(moduleType);
                if (meshExtras.Has(moduleTypeStr)) {
                    double meshCustomValue = meshExtras.Get(moduleTypeStr).Get<double>();
                    attribute.armor = meshCustomValue;
                    std::cout << "armor: " << meshCustomValue << std::endl;
                }
                moduleType = Type::Module;
                moduleTypeStr = TypeToString(moduleType);
                if (meshExtras.Has(moduleTypeStr)) {
                    std::string meshCustomValue = meshExtras.Get(moduleTypeStr).Get<std::string>();
                    attribute.module = StringToModule(meshCustomValue);
                    //TODO:Прописать получение модуля в extra.module
                    std::cout << "module: " << meshCustomValue << std::endl;
                }
            }
            const tinygltf::Accessor& accessor = model.accessors[primitive.attributes.at("POSITION")];
            const tinygltf::BufferView& bufferView = model.bufferViews[accessor.bufferView];

            // cast to float type read only. Use accessor and bufview byte offsets to determine where position data 
            // is located in the buffer.
            const tinygltf::Buffer& buffer = model.buffers[bufferView.buffer];
            // bufferView byteoffset + accessor byteoffset tells you where the actual position data is within the buffer. From there
            // you should already know how the data needs to be interpreted.
            const float* positions = reinterpret_cast<const float*>(&buffer.data[bufferView.byteOffset + accessor.byteOffset]);

            const tinygltf::Accessor& accessorIndices = model.accessors[primitive.indices];
            const tinygltf::BufferView& indexView = model.bufferViews[accessorIndices.bufferView];
            const tinygltf::Buffer& indexBuffer = model.buffers[indexView.buffer];

            const uint16_t* indices = reinterpret_cast<const uint16_t*>(&indexBuffer.data[indexView.byteOffset + accessorIndices.byteOffset]);


            // From here, you choose what you wish to do with this position data. In this case, we  will display it out.
            for (size_t i = 0; i < accessorIndices.count; i += 3) {
                // Positions are Vec3 components, so for each vec3 stride, offset for x, y, and z.
                glm::dvec3 v1 = glm::dvec3(positions[indices[i] * 3 + 0], positions[indices[i] * 3 + 1], positions[indices[i] * 3 + 2]);
                glm::dvec3 v2 = glm::dvec3(positions[indices[i + 1] * 3 + 0], positions[indices[i + 1] * 3 + 1], positions[indices[i + 1] * 3 + 2]);
                glm::dvec3 v3 = glm::dvec3(positions[indices[i + 2] * 3 + 0], positions[indices[i + 2] * 3 + 1], positions[indices[i + 2] * 3 + 2]);
                ObjectGeometry::Triangle triangle;
                triangle.vertex1 = v1;
                triangle.vertex2 = v2;
                triangle.vertex3 = v3;
                triangle.index = indices[i];
                triangle.extra.armor = attribute.armor;
                triangle.extra.module = attribute.module;
                geometryVec.push_back(triangle);
            }
        }
    }


    if (!warn.empty()) {
    }

    if (!err.empty()) {
    }

    if (!ret) {
    }

    return geometryVec;
}

std::string ObjectGeometry::ModuleToString(Module module)
{
    switch (module)
    {
    case Module::Frame:
        return "frame";
        break;
    case Module::FrameCritical:
        return "frameCritical";
        break;
    case Module::Engine:
        return "engine";
        break;
    case Module::Rotor:
        return "rotor";
        break;
    case Module::Battery:
        return "battery";
        break;
    case Module::Receiver:
        return "receiver";
        break;
    case Module::Transmitter:
        return "transmitter";
        break;
    case Module::Controller:
        return "controller";
        break;
    default:
        return "";
        break;
    }
}

std::string ObjectGeometry::TypeToString(Type type)
{
    switch (type)
    {
    case Type::Armor:
        return "armor";
        break;
    case Type::Module:
        return "module";
        break;
    default:
        return "";
        break;
    }
    return std::string();
}

ObjectGeometry::Attributes::Module ObjectGeometry::StringToModule(std::string moduleString)
{
    if (moduleString == "frame") {
        return Module::Frame;
    }
    else if (moduleString == "frameCritical") {
        return Module::FrameCritical;
    }
    else if (moduleString == "engine")
    {
        return Module::Engine;
    }
    else if (moduleString == "rotor")
    {
        return Module::Rotor;
    }
    else if (moduleString == "battery")
    {
        return Module::Battery;
    }
    else if (moduleString == "receiver")
    {
        return Module::Receiver;
    }
    else if (moduleString == "transmitter")
    {
        return Module::Transmitter;
    }
    else if (moduleString == "controller")
    {
        return Module::Controller;
    }
    else {
        return Module::NotDefined;
    }
}

ObjectGeometry::ObjectGeometry()
{
	

}