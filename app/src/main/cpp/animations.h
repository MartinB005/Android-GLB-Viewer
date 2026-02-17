#ifndef OPENGL_NATIVE_ANIMATIONS_H
#define OPENGL_NATIVE_ANIMATIONS_H


float animationTime = 0.0f;

std::vector<double> translate(const float* values, int frame, float alpha) {
    glm::vec3 v1 = glm::make_vec3(values + frame*3);
    glm::vec3 v2 = glm::make_vec3(values + (frame+1)*3);
    glm::vec3 v = glm::mix(v1,v2,alpha);
    return {v.x,v.y,v.z};
}

std::vector<double> rotate(const float* values, int frame, float alpha) {
    glm::quat q1 = glm::make_quat(values + frame * 4);
    glm::quat q2 = glm::make_quat(values + (frame + 1) * 4);
    glm::quat q = glm::slerp(q1, q2, alpha);
    return {q.x, q.y, q.z, q.w};
}

std::vector<double> scale(const float* values, int frame, float alpha) {
    glm::vec3 s1 = glm::make_vec3(values + frame * 3);
    glm::vec3 s2 = glm::make_vec3(values + (frame + 1) * 3);
    glm::vec3 s = glm::mix(s1, s2, alpha);
    return {s.x, s.y, s.z};
}

void applyAnimation(tinygltf::Model& model, const tinygltf::AnimationChannel& channel,
                    const tinygltf::Accessor& outputAcc, int frame, float alpha) {
    const tinygltf::BufferView& outView = model.bufferViews[outputAcc.bufferView];
    const tinygltf::Buffer& outBuf = model.buffers[outView.buffer];

    const float* values = reinterpret_cast<const float*>(
            &outBuf.data[outView.byteOffset]);

    tinygltf::Node& node = model.nodes[channel.target_node];

    if (channel.target_path == "translation") {
        node.translation = translate(values, frame, alpha);

    } else if (channel.target_path == "rotation") {
        node.rotation = rotate(values, frame, alpha);

    } else if (channel.target_path == "scale") {
        node.scale = scale(values, frame, alpha);
    }
}

void applyChannel(tinygltf::Model& model, const tinygltf::Animation& anim,
                  const tinygltf::AnimationChannel& channel, float time) {

    const tinygltf::AnimationSampler& sampler = anim.samplers[channel.sampler];
    const tinygltf::Accessor& inputAcc = model.accessors[sampler.input];
    const tinygltf::Accessor& outputAcc = model.accessors[sampler.output];

    const tinygltf::BufferView& inView = model.bufferViews[inputAcc.bufferView];
    const tinygltf::Buffer& inBuf = model.buffers[inView.buffer];

    const float* times = reinterpret_cast<const float*>(
            &inBuf.data[inView.byteOffset]);

    float duration = times[inputAcc.count - 1];
    float t = fmod(time, duration);

    int frame = 0;
    for (int i = 0; i < inputAcc.count - 1; i++)
        if (t >= times[i] && t <= times[i+1]) {
            frame = i;
            break;
        }

    float t1 = times[frame];
    float t2 = times[frame+1];
    float alpha = (t - t1) / (t2 - t1);

    applyAnimation(model, channel, outputAcc, frame, alpha);
}

void updateAnimation(tinygltf::Model& model, float time) {
    if (model.animations.empty()) return;

    const tinygltf::Animation& anim = model.animations[0];

    for (auto& channel : anim.channels) {
        applyChannel(model, anim, channel, time);
    }
}

void animNextFrame(tinygltf::Model& model) {
    updateAnimation(model, animationTime);
    animationTime += 0.032f;
}


#endif //OPENGL_NATIVE_ANIMATIONS_H
