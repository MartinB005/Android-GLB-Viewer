//
// Created by martin-belej on 2/11/26.
//

#ifndef OPENGL_NATIVE_SKINNING_H
#define OPENGL_NATIVE_SKINNING_H

#include "glm/gtc/type_ptr.hpp"

struct SkinObject {
    std::vector<int> joints;
    std::vector<glm::mat4> inverseBindMatrices;
    std::vector<glm::mat4> jointMatrices;
    int skeletonRoot = -1;
};

std::vector<SkinObject> skins;

void loadSkins(tinygltf::Model& model) {
    for (auto& s : model.skins) {
        SkinObject skin;
        skin.joints = s.joints;

        if (s.inverseBindMatrices >= 0) {
            const tinygltf::Accessor& acc =
                    model.accessors[s.inverseBindMatrices];
            const tinygltf::BufferView& bv =
                    model.bufferViews[acc.bufferView];
            const tinygltf::Buffer& buf =
                    model.buffers[bv.buffer];

            const float* data = reinterpret_cast<const float*>(
                    &buf.data[bv.byteOffset + acc.byteOffset]);

            for (size_t i = 0; i < acc.count; i++)
                skin.inverseBindMatrices.push_back(
                        glm::make_mat4(data + i * 16));
        }

        skin.jointMatrices.resize(skin.joints.size());
        skins.push_back(skin);
    }
}

glm::mat4 getLocalMatrix(const tinygltf::Node& node) {
    glm::mat4 m(1.0f);

    if (node.matrix.size() == 16)
        return glm::make_mat4(node.matrix.data());

    if (node.translation.size() == 3)
        m = glm::translate(m,
                           glm::vec3(node.translation[0],
                                     node.translation[1],
                                     node.translation[2]));

    if (node.rotation.size() == 4) {
        glm::quat q(node.rotation[3],
                    node.rotation[0],
                    node.rotation[1],
                    node.rotation[2]);
        m *= glm::mat4_cast(q);
    }

    if (node.scale.size() == 3)
        m = glm::scale(m,
                       glm::vec3(node.scale[0],
                                 node.scale[1],
                                 node.scale[2]));

    return m;
}

void computeNodeMatrices(tinygltf::Model& model,
                         std::vector<glm::mat4>& nodeMats,
                         int nodeIndex,
                         glm::mat4 parent) {
    const tinygltf::Node& node = model.nodes[nodeIndex];

    glm::mat4 local = getLocalMatrix(node);
    glm::mat4 global = parent * local;

    nodeMats[nodeIndex] = global;

    for (int child : node.children)
        computeNodeMatrices(model,nodeMats,child,global);
}

void updateSkins(tinygltf::Model& model, GLuint joints_u) {
    std::vector<glm::mat4> nodeMatrices(model.nodes.size());
    for (int n : model.scenes[model.defaultScene].nodes)
        computeNodeMatrices(model,nodeMatrices,n,glm::mat4(1));

    if (!skins.empty()) {
        SkinObject& skin = skins[0];

        for (size_t i=0;i<skin.joints.size();i++) {
            int jointIndex = skin.joints[i];
            skin.jointMatrices[i] =
                    nodeMatrices[jointIndex] *
                    skin.inverseBindMatrices[i];
        }

        glUniformMatrix4fv(joints_u,
                           skin.jointMatrices.size(),
                           GL_FALSE,
                           glm::value_ptr(skin.jointMatrices[0]));
    }

}




#endif //OPENGL_NATIVE_SKINNING_H
