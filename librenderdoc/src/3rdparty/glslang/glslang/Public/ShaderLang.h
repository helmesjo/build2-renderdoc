// Compatibility shim: RenderDoc includes "glslang/glslang/Public/ShaderLang.h".
// The packaged header is <glslang/Public/ShaderLang.h>.
#pragma once
#include <glslang/Public/ShaderLang.h>

// workaround for glslang's global init lock. When glslang is linked statically the lock can be
// destroyed before our shutdown functions run at exit, and FinalizeProcess() then aborts trying to
// lock it. It only frees memory, so skip it and let the process exit clean up.
#ifndef GLSLANG_IS_SHARED_LIBRARY
namespace glslang
{
inline void SkipFinalizeProcess()
{
}
};    // namespace glslang

#define FinalizeProcess SkipFinalizeProcess
#endif

// RenderDoc's bundled glslang adds TShader::setIOLocationBase(), which stock glslang doesn't have.
// Emulate it by offsetting the automatically assigned I/O locations in the generated SPIR-V.
//
// The types are only renamed where SPIR-V is generated (GlslangToSpv.h was included first).
// Elsewhere they are used in function signatures, which must keep the original names to link.
#ifdef GLSLANG_SPIRV_LOGGER_H
#include <stddef.h>
#include <stdint.h>
#include <map>
#include <vector>

namespace glslang
{
// calls func(index, location) for each input/output variable, in declaration order. location points
// to the variable's location in the SPIR-V, or is NULL if it has none.
template <typename Func>
void ForEachIOVariable(std::vector<uint32_t> &spirv, Func func)
{
  const uint32_t OpVariable = 59, OpDecorate = 71;
  const uint32_t DecorationLocation = 30;
  const uint32_t StorageInput = 1, StorageOutput = 3;

  // decorations always come before the variables
  std::map<uint32_t, uint32_t *> locations;
  size_t index = 0;

  // skip the SPIR-V header
  for(size_t i = 5; i < spirv.size() && (spirv[i] >> 16) != 0; i += spirv[i] >> 16)
  {
    const uint32_t op = spirv[i] & 0xffff;

    if(op == OpDecorate && spirv[i + 2] == DecorationLocation)
    {
      locations[spirv[i + 1]] = &spirv[i + 3];
    }
    else if(op == OpVariable && (spirv[i + 3] == StorageInput || spirv[i + 3] == StorageOutput))
    {
      auto it = locations.find(spirv[i + 2]);
      func(index++, it == locations.end() ? NULL : it->second);
    }
  }
}

struct TIOBaseIntermediate
{
  TIntermediate *intermediate = NULL;
  int ioLocationBase = 0;
  // for each input/output, whether its location was assigned automatically
  std::vector<bool> automatic;
};

// these forward to the glslang types instead of inheriting, as glslang is built without RTTI
class TIOBaseShader
{
public:
  explicit TIOBaseShader(EShLanguage s) : shader(s) {}
  void setIOLocationBase(int base) { ioLocationBase = base; }
  void setAutoMapBindings(bool map) { shader.setAutoMapBindings(map); }
  void setAutoMapLocations(bool map) { shader.setAutoMapLocations(map); }
  void setEntryPoint(const char *entryPoint) { shader.setEntryPoint(entryPoint); }
  void setStringsWithLengthsAndNames(const char *const *strs, const int *lengths,
                                     const char *const *names, int count)
  {
    shader.setStringsWithLengthsAndNames(strs, lengths, names, count);
  }
  bool parse(const TBuiltInResource *resources, int defaultVersion, bool forwardCompatible,
             EShMessages messages)
  {
    return shader.parse(resources, defaultVersion, forwardCompatible, messages);
  }
  const char *getInfoLog() { return shader.getInfoLog(); }
  const char *getInfoDebugLog() { return shader.getInfoDebugLog(); }

private:
  friend class TIOBaseProgram;

  TShader shader;
  int ioLocationBase = 0;
};

class TIOBaseProgram
{
public:
  void addShader(TIOBaseShader *shader)
  {
    stages[shader->shader.getStage()].ioLocationBase = shader->ioLocationBase;
    program.addShader(&shader->shader);
  }
  bool link(EShMessages messages) { return program.link(messages); }
  bool mapIO()
  {
    // before mapping, only explicit locations are present
    for(int s = 0; s < EShLangCount; s++)
    {
      TIntermediate *intermediate = program.getIntermediate(EShLanguage(s));
      if(!intermediate)
        continue;

      std::vector<uint32_t> spirv;
      GlslangToSpv(*intermediate, spirv);

      std::vector<bool> &automatic = stages[s].automatic;
      automatic.clear();
      ForEachIOVariable(spirv, [&automatic](size_t, uint32_t *location) {
        automatic.push_back(location == NULL);
      });
    }

    return program.mapIO();
  }
  TIOBaseIntermediate *getIntermediate(EShLanguage stage)
  {
    stages[stage].intermediate = program.getIntermediate(stage);
    return stages[stage].intermediate ? &stages[stage] : NULL;
  }
  const char *getInfoLog() { return program.getInfoLog(); }
  const char *getInfoDebugLog() { return program.getInfoDebugLog(); }

private:
  TProgram program;
  TIOBaseIntermediate stages[EShLangCount];
};

inline void GlslangToSpv(const TIOBaseIntermediate &stage, std::vector<uint32_t> &spirv,
                         SpvOptions *options = NULL)
{
  GlslangToSpv(*stage.intermediate, spirv, options);

  // nothing to offset unless mapIO() was used
  if(stage.automatic.empty())
    return;

  // match variables by index, as IDs change with the options
  ForEachIOVariable(spirv, [&stage](size_t index, uint32_t *location) {
    if(location && index < stage.automatic.size() && stage.automatic[index])
      *location += stage.ioLocationBase;
  });
}
};    // namespace glslang

#define TShader TIOBaseShader
#define TProgram TIOBaseProgram
#define TIntermediate TIOBaseIntermediate
#endif
