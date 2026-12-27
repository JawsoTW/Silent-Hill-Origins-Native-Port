# sho-decomp-clean port 2100: librw with its OpenGL 3 backend (RW_GL3), on the game's own window.
#
# librw (aap/librw) is left untouched in its folder (PS2X_LIBRW_DIR). Its sources are copied into the build folder
# (librw_gl3/) and two things are changed in the copy:
#   1. Its OpenGL loader (glad 1) is renamed glad_gl* -> rwglad_gl*, GLAD_GL_* -> RWGLAD_GL_*, gladLoad* ->
#      rwgladLoad*, GLVersion -> rwGLVersion. raylib has its own glad (2) with the same glad_gl* names; both in one
#      exe would not link.
#   2. gl3device.cpp's GLFW code learns to use a window that is already open (rw::gl3::ps2xAdoptWindow = 1):
#      no window of its own, no glfwTerminate, the window not destroyed. Port 6601: the same change in its SDL3 code
#      (the game's window is SDL3's since then; LIBRW_SDL3).
#   3. (port 2101) rw::gl3::ps2xForgetGlState(): librw forgets the OpenGL state it thinks is set, for drawing in a
#      context raylib draws in too.
#   5. (port 2105) gl3device.cpp: rw::gl3::ps2xBlend, the GS's blends librw hasn't got (subtract, reverse subtract,
#      the frame's alpha kept: glBlendEquationSeparate / glBlendFuncSeparate), for the game's effects and 2D.
#   4. (port 2103) gl3immed.cpp: rw::gl3::im3dOverrideShader, a shader of the game's for librw's immediate 3D (as
#      librw's own im2dOverrideShader is for its 2D): the levels and models drawn with the game's lights, torch, fog.
# Every change is checked: if librw's text has moved on, cmake stops and says which one.
#
# In: PS2X_LIBRW_DIR. Out: PS2X_LIBRW_GL3_DIR (the copy, used as librw's include folder), PS2X_LIBRW_GL3_SRC.

set(PS2X_LIBRW_GL3_DIR "${CMAKE_CURRENT_BINARY_DIR}/librw_gl3")

function(ps2x_librw_write path text)
    # rewrite only when the text changed: otherwise every cmake run would rebuild librw
    set(old "")
    if(EXISTS "${path}")
        file(READ "${path}" old)
    endif()
    if(NOT old STREQUAL text)
        file(WRITE "${path}" "${text}")
    endif()
endfunction()

function(ps2x_librw_replace var what old new)
    # the old text must be there exactly once
    string(REPLACE "${old}" "" without "${${var}}")
    string(LENGTH "${${var}}" n1)
    string(LENGTH "${without}" n2)
    string(LENGTH "${old}" n3)
    math(EXPR times "(${n1} - ${n2}) / ${n3}")
    if(NOT times EQUAL 1)
        message(FATAL_ERROR "port 2100 (librw GL3): librw's ${what} is not as expected (found ${times} times); librw has changed (want 18532c2)")
    endif()
    string(REPLACE "${old}" "${new}" out "${${var}}")
    set(${var} "${out}" PARENT_SCOPE)
endfunction()

function(ps2x_librw_rename_glad var)
    string(REPLACE "glad_gl" "rwglad_gl" t "${${var}}")
    string(REPLACE "GLAD_GL_" "RWGLAD_GL_" t "${t}")
    string(REPLACE "gladLoad" "rwgladLoad" t "${t}")
    string(REPLACE "GLVersion" "rwGLVersion" t "${t}")
    set(${var} "${t}" PARENT_SCOPE)
endfunction()

# the files changed below are not copied as they are
file(COPY "${PS2X_LIBRW_DIR}/rw.h" DESTINATION "${PS2X_LIBRW_GL3_DIR}")
file(COPY "${PS2X_LIBRW_DIR}/src" DESTINATION "${PS2X_LIBRW_GL3_DIR}"
    PATTERN "gl3device.cpp" EXCLUDE
    PATTERN "gl3immed.cpp" EXCLUDE
    PATTERN "gl3raster.cpp" EXCLUDE # (port 11760)
    PATTERN "glad.c" EXCLUDE
    PATTERN "glad.h" EXCLUDE)

# port 13901: the OpenGL loader is our own glad for OpenGL 4.6 core (cmake/librw_glad46: glad 0.1.36, the same
# extensions and librw's own changes made again), not librw's 3.3 one, so every OpenGL 4.6 call can be named; asked
# for 3.3 (librw on the shared base) it loads exactly what librw's did. PS2X_13901_OFF=ON at cmake: librw's own, as before
option(PS2X_13901_OFF "port 13901 off: librw's own OpenGL 3.3 loader" OFF)
foreach(f glad.c glad.h)
    if(PS2X_13901_OFF)
        file(READ "${PS2X_LIBRW_DIR}/src/gl/glad/${f}" t)
    else()
        file(READ "${CMAKE_CURRENT_LIST_DIR}/librw_glad46/${f}" t)
    endif()
    ps2x_librw_rename_glad(t)
    ps2x_librw_write("${PS2X_LIBRW_GL3_DIR}/src/gl/glad/${f}" "${t}")
endforeach()

# port 11760: TEXTURE QUALITY SHARP: the small copies (mipmaps) librw makes itself for an RGBA 8-bit texture
# (AUTOMIPMAP) made by ps2x_texq_11760.c instead (linear light, weighted by alpha); ORIGINAL, other formats, or no
# memory: glGenerateMipmap, as before
file(READ "${PS2X_LIBRW_DIR}/src/gl/gl3raster.cpp" t)
ps2x_librw_replace(t "rasterUnlock (port 11760)" "void
rasterUnlock(Raster *raster, int32 level)
{" "// port 11760 (ps2x_texq_11760.c): TEXTURE QUALITY SHARP's small copies, uploaded as librw uploads a level
extern \"C\" int ps2xTexQ11760Mips(const unsigned char *rgba, int w, int h,
	void (*put)(int level, int w, int h, const unsigned char *rgba, void *user), void *user);
static void
ps2xTexQ11760PutGl(int level, int w, int h, const unsigned char *rgba, void *user)
{
	Gl3Raster *natras = (Gl3Raster*)user;
	glTexImage2D(GL_TEXTURE_2D, level, natras->internalFormat, w, h, 0, natras->format, natras->type, rgba);
}

void
rasterUnlock(Raster *raster, int32 level)
{")
ps2x_librw_replace(t "rasterUnlock's mipmaps (port 11760)" "			if(level == 0 && natras->autogenMipmap)
				glGenerateMipmap(GL_TEXTURE_2D);" "			if(level == 0 && natras->autogenMipmap &&
			   (natras->isCompressed || natras->format != GL_RGBA || natras->type != GL_UNSIGNED_BYTE ||
			    ps2xTexQ11760Mips((const unsigned char*)raster->pixels, raster->width, raster->height,
			                      ps2xTexQ11760PutGl, natras) == 0))
				glGenerateMipmap(GL_TEXTURE_2D);")
ps2x_librw_write("${PS2X_LIBRW_GL3_DIR}/src/gl/gl3raster.cpp" "${t}")

file(READ "${PS2X_LIBRW_DIR}/src/gl/gl3device.cpp" t)
# port 11740: TEXTURE FILTERING (PC SETTINGS): setFilterMode uses the option's anisotropy for the smooth (linear)
# filters (ps2x_aniso_11740.c; OFF = the texture's own, as before), clamped to the GPU's most, and sets it whenever the
# bound raster's record differs (librw set it only when the filter changed as well, so a change never reached a
# texture already set). PS2X_11740_OFF=1: the texture's own, as before
ps2x_librw_replace(t "setFilterMode (port 11740)" "static void
setFilterMode(uint32 stage, int32 filter, int32 maxAniso = 1)
{
	if(rwStateCache.texstage[stage].filter != (Texture::FilterMode)filter){
		rwStateCache.texstage[stage].filter = (Texture::FilterMode)filter;
		Raster *raster = rwStateCache.texstage[stage].raster;
		if(raster){
			Gl3Raster *natras = PLUGINOFFSET(Gl3Raster, rwStateCache.texstage[stage].raster, nativeRasterOffset);
			if(natras->filterMode != filter){
				setActiveTexture(stage);
				if(natras->autogenMipmap || natras->numLevels > 1){
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filterConvMap_MIP[filter]);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filterConvMap_NoMIP[filter]);
				}else{
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filterConvMap_NoMIP[filter]);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filterConvMap_NoMIP[filter]);
				}
				natras->filterMode = filter;
			}
			if(natras->maxAnisotropy != maxAniso){
				setActiveTexture(stage);
				glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, (float)maxAniso);
				natras->maxAnisotropy = maxAniso;
			}
		}
	}
}" "extern \"C\" int ps2xAniso11740For(int texAniso, int linear); // port 11740 (ps2x_aniso_11740.c)
static void
setFilterMode(uint32 stage, int32 filter, int32 maxAniso = 1)
{
	// port 11740: TEXTURE FILTERING: the option's anisotropy for the smooth filters (LINEAR, MIPLINEAR,
	// LINEARMIPLINEAR: even numbers), never above the GPU's most; nearest ones keep the texture's own
	maxAniso = ps2xAniso11740For(maxAniso, filter > 0 && (filter & 1) == 0);
	if(maxAnisotropy >= 1.0f && maxAniso > (int32)maxAnisotropy)
		maxAniso = (int32)maxAnisotropy;
	if(maxAniso < 1)
		maxAniso = 1;
	Raster *raster = rwStateCache.texstage[stage].raster;
	if(rwStateCache.texstage[stage].filter != (Texture::FilterMode)filter){
		rwStateCache.texstage[stage].filter = (Texture::FilterMode)filter;
		if(raster){
			Gl3Raster *natras = PLUGINOFFSET(Gl3Raster, raster, nativeRasterOffset);
			if(natras->filterMode != filter){
				setActiveTexture(stage);
				if(natras->autogenMipmap || natras->numLevels > 1){
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filterConvMap_MIP[filter]);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filterConvMap_NoMIP[filter]);
				}else{
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filterConvMap_NoMIP[filter]);
					glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filterConvMap_NoMIP[filter]);
				}
				natras->filterMode = filter;
			}
		}
	}
	// (port 11740: out of the filter check: the raster's own record says whether it is set already)
	if(raster){
		Gl3Raster *natras = PLUGINOFFSET(Gl3Raster, raster, nativeRasterOffset);
		if(natras->maxAnisotropy != maxAniso){
			setActiveTexture(stage);
			glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, (float)maxAniso);
			natras->maxAnisotropy = maxAniso;
		}
	}
}")
ps2x_librw_rename_glad(t)
ps2x_librw_replace(t "openGLFW"
"static int
openGLFW(EngineOpenParams *openparams)
{
"
"// sho-decomp-clean port 2100: 1 = draw in the window the game already opened (*openparams->window, its GL context
// current on this thread) instead of opening one
int ps2xAdoptWindow = 0;

static int
openGLFW(EngineOpenParams *openparams)
{
")
ps2x_librw_replace(t "closeGLFW"
"	glfwTerminate();
"
"	if(!ps2xAdoptWindow) // (port 2100: GLFW belongs to the game)
		glfwTerminate();
")
ps2x_librw_replace(t "startGLFW"
"startGLFW(void)
{
	GLFWwindow *win;
	DisplayMode *mode;

	mode = &glGlobals.modes[glGlobals.currentMode];
"
"startGLFW(void)
{
	GLFWwindow *win;
	DisplayMode *mode;

	mode = &glGlobals.modes[glGlobals.currentMode];

	if(ps2xAdoptWindow){ // port 2100: the game's window and its context
		win = glGlobals.pWindow ? *glGlobals.pWindow : nil;
		if(win == nil || glfwGetCurrentContext() != win){
			RWERROR((ERR_GENERAL, \"no current window to draw in\"));
			return 0;
		}
		gl3Caps.gles = glfwGetWindowAttrib(win, GLFW_CLIENT_API) == GLFW_OPENGL_ES_API;
		gl3Caps.glversion = glfwGetWindowAttrib(win, GLFW_CONTEXT_VERSION_MAJOR)*10 +
			glfwGetWindowAttrib(win, GLFW_CONTEXT_VERSION_MINOR);
		goto adopted;
	}
")
ps2x_librw_replace(t "startGLFW's context"
"	glfwMakeContextCurrent(win);

	/* Init GLAD */
"
"	glfwMakeContextCurrent(win);
adopted:

	/* Init GLAD */
")
ps2x_librw_replace(t "stopGLFW"
"	glfwDestroyWindow(glGlobals.window);
"
"	if(!ps2xAdoptWindow) // (port 2100: the game's window)
		glfwDestroyWindow(glGlobals.window);
")
# port 6601: the same "use the game's window" change in gl3device.cpp's SDL3 code (librw built with LIBRW_SDL3 when the
# game's window is SDL3's, PS2X_SDL3_WINDOW): no window or context of its own, the window not destroyed, and the
# camera's size in pixels (as GLFW's framebuffer size was). Only the code for the build's window system is compiled.
ps2x_librw_replace(t "openSDL3"
"static int
openSDL3(EngineOpenParams *openparams)
{
"
"// sho port 6601: 1 = draw in the SDL3 window the game already opened (*openparams->window, its GL context current
// on this thread) instead of opening one
int ps2xAdoptWindow = 0;
// sho port 6625: with ps2xAdoptWindow, OpenGL's functions from here instead of the window's context (RENDERER VULKAN:
// the game's OpenGL answered on SDL_GPU, the window has no OpenGL context)
void *(*ps2xGetProc)(const char *) = nil;

static int
openSDL3(EngineOpenParams *openparams)
{
")
ps2x_librw_replace(t "startSDL3"
"startSDL3(void)
{
	SDL_Window *win;
	SDL_GLContext ctx;
	DisplayMode *mode;

	mode = &glGlobals.modes[glGlobals.currentMode];
"
"startSDL3(void)
{
	SDL_Window *win;
	SDL_GLContext ctx;
	DisplayMode *mode;

	mode = &glGlobals.modes[glGlobals.currentMode];

	if(ps2xAdoptWindow){ // port 6601: the game's window and its context
		win = glGlobals.pWindow ? *glGlobals.pWindow : nil;
		ctx = SDL_GL_GetCurrentContext();
		if(win == nil || (ps2xGetProc == nil && (ctx == nil || SDL_GL_GetCurrentWindow() != win))){ // (6625: no context with ps2xGetProc)
			RWERROR((ERR_GENERAL, \"no current window to draw in\"));
			return 0;
		}
		{ // the context's real version, as GLFW reads it (\"4.6.0 NVIDIA...\", \"OpenGL ES 3.2 ...\")
			typedef const unsigned char *(*Ps2xGetString)(unsigned int);
			Ps2xGetString getString = ps2xGetProc ? (Ps2xGetString)ps2xGetProc(\"glGetString\") : (Ps2xGetString)SDL_GL_GetProcAddress(\"glGetString\");
			const char *v = getString ? (const char*)getString(0x1F02) : nil; // GL_VERSION
			int major = 3, minor = 3;
			if(v){
				const char *p = v;
				while(*p && (*p < '0' || *p > '9'))
					p++;
				sscanf(p, \"%d.%d\", &major, &minor);
			}
			gl3Caps.gles = v && strstr(v, \"OpenGL ES\") != nil;
			gl3Caps.glversion = major*10 + minor;
		}
		goto adopted;
	}
")
ps2x_librw_replace(t "startSDL3's context"
"	ctx = SDL_GL_CreateContext(win);

	if (!((gl3Caps.gles ? rwgladLoadGLES2Loader : rwgladLoadGLLoader) ((GLADloadproc) SDL_GL_GetProcAddress, gl3Caps.glversion)) ) {
		RWERROR((ERR_GENERAL, \"rwgladLoadGLLoader failed\"));
		SDL_GL_DestroyContext(ctx);
		SDL_DestroyWindow(win);
"
"	ctx = SDL_GL_CreateContext(win);
adopted:

	if (!((gl3Caps.gles ? rwgladLoadGLES2Loader : rwgladLoadGLLoader) (ps2xGetProc ? (GLADloadproc) ps2xGetProc : (GLADloadproc) SDL_GL_GetProcAddress, gl3Caps.glversion)) ) { // (port 6625: ps2xGetProc)
		RWERROR((ERR_GENERAL, \"rwgladLoadGLLoader failed\"));
		if(!ps2xAdoptWindow){ // (port 6601: the game's)
			SDL_GL_DestroyContext(ctx);
			SDL_DestroyWindow(win);
		}
")
ps2x_librw_replace(t "stopSDL3"
"	SDL_GL_DestroyContext(glGlobals.glcontext);
	SDL_DestroyWindow(glGlobals.window);
	return 1;
"
"	if(!ps2xAdoptWindow){ // (port 6601: the game's window and context)
		SDL_GL_DestroyContext(glGlobals.glcontext);
		SDL_DestroyWindow(glGlobals.window);
	}
	return 1;
")
ps2x_librw_replace(t "getFramebufferRect (SDL3)"
"#elif defined(LIBRW_SDL3)
		SDL_GetWindowSize(glGlobals.window, &r.w, &r.h);
"
"#elif defined(LIBRW_SDL3)
		SDL_GetWindowSizeInPixels(glGlobals.window, &r.w, &r.h); // (port 6601: in pixels, as GLFW's framebuffer size)
")
# port 2101: librw forgets the OpenGL state it thinks is set (raylib draws in the same context in between)
# port 2105: the GS's blends: an equation and the alpha's own factors on top of librw's SRCBLEND / DESTBLEND
ps2x_librw_replace(t "flushGlRenderState's blend"
"	if(oldGlState.srcblend != curGlState.srcblend ||
	   oldGlState.destblend != curGlState.destblend){
		oldGlState.srcblend = curGlState.srcblend;
		oldGlState.destblend = curGlState.destblend;
		glBlendFunc(oldGlState.srcblend, oldGlState.destblend);
	}
"
"	if(oldGlState.srcblend != curGlState.srcblend ||
	   oldGlState.destblend != curGlState.destblend ||
	   memcmp(&ps2xBlend, &ps2xBlendSet, sizeof(ps2xBlend)) != 0){ // (port 2105)
		oldGlState.srcblend = curGlState.srcblend;
		oldGlState.destblend = curGlState.destblend;
		ps2xBlendSet = ps2xBlend;
		if(ps2xBlend.srcA >= 0)
			glBlendFuncSeparate(oldGlState.srcblend, oldGlState.destblend, ps2xBlend.srcA, ps2xBlend.dstA);
		else
			glBlendFunc(oldGlState.srcblend, oldGlState.destblend);
		glBlendEquationSeparate(ps2xBlend.eq, ps2xBlend.eqA);
	}
")
ps2x_librw_replace(t "flushGlRenderState"
"void
flushGlRenderState(void)
{
"
"// sho-decomp-clean port 2105: the GS's blends librw's render states can't say: the equation (GL_FUNC_ADD,
// GL_FUNC_SUBTRACT, GL_FUNC_REVERSE_SUBTRACT...) for colour and alpha, and the alpha's own factors (srcA < 0: as the
// colour's). Set before a draw, put back to {ADD, ADD, -1, -1} after
struct Ps2xBlend { int eq, eqA, srcA, dstA; };
Ps2xBlend ps2xBlend = { GL_FUNC_ADD, GL_FUNC_ADD, -1, -1 };
static Ps2xBlend ps2xBlendSet = { -1, -1, -2, -2 };

void
flushGlRenderState(void)
{
")
ps2x_librw_replace(t "resetRenderState"
"		bindTexture(whitetex);
	}
	setActiveTexture(0);
}
"
"		bindTexture(whitetex);
	}
	setActiveTexture(0);
}

// sho-decomp-clean port 2101: the game's other drawing (raylib, same context) changed OpenGL's state behind librw's
// back: librw forgets what it thought was set (states, bound textures, program) and sets all of its own again
extern Shader *currentShader;
void
ps2xForgetGlState(void)
{
	currentShader = nil;
	// (port 2104: and the textures it thinks are bound: resetRenderState binds its white one only where its own record
	// says another is bound, and keeps the raster it last set, so the next draw with that raster bound nothing)
	for(int i = 0; i < MAXNUMSTAGES; i++){
		rwStateCache.texstage[i].raster = nil;
		boundTexture[i] = ~0u;
	}
	ps2xBlendSet.eq = -1; // (port 2105: set again on the next draw)
	resetRenderState();
	// no rw::Camera begins these frames: the fog distances it sets kept apart (the fog is off; equal ones made
	// the shader's fog factor 0, the picture the fog colour), and every uniform sent again
	if(rwStateCache.fogStart == rwStateCache.fogEnd){
		rwStateCache.fogStart = 0.0f;
		rwStateCache.fogEnd = 1.0f;
	}
	for(int i = 0; i < RWGL_NUM_STATES; i++)
		uniformStateDirty[i] = true;
	stateDirty = 1;
	sceneDirty = 1;
	objectDirty = 1;
}
")
ps2x_librw_write("${PS2X_LIBRW_GL3_DIR}/src/gl/gl3device.cpp" "${t}")

# port 2103: librw's immediate 3D can use a shader of the game's (nil = librw's own, as before)
file(READ "${PS2X_LIBRW_DIR}/src/gl/gl3immed.cpp" t)
ps2x_librw_replace(t "im3dShader"
"static Shader *im3dShader;
"
"static Shader *im3dShader;
// sho-decomp-clean port 2103: set = im3d draws with this shader instead (the game's levels and models, lit as the game
// lights them); the caller sets its own uniforms after rw::im3d::Transform
Shader *im3dOverrideShader;
")
ps2x_librw_replace(t "im3DTransform's shader"
"	}else
		im3dShader->use();
"
"	}else if(im3dOverrideShader) // (port 2103)
		im3dOverrideShader->use();
	else
		im3dShader->use();
")
# port 6000: im3d from a vertex buffer the caller keeps on the GPU: im3DTransform as above, without the upload (the
# vertices are in vbo already, as Im3DVertex); RenderPrimitive / End as after Transform. PS2X_6000_OFF=1: never called
ps2x_librw_replace(t "im3DEnd (port 6000)"
"void
im3DEnd(void)
{"
"// sho-decomp-clean port 6000 (ps2x_librw_draw.cpp: levels and still models kept on the GPU)
void
ps2xIm3DTransformKept6000(uint32 vbo, int32 numVertices, Matrix *world, uint32 flags)
{
	if(world == nil){
		static Matrix ident;
		ident.setIdentity();
		world = &ident;
	}
	setWorldMatrix(world);
	if(flags & im3d::LIGHTING){
		setMaterial(im3dMaterialColor, im3dSurfaceProps);
		int32 vsBits = lightingCB();
		(void)vsBits;
		defaultShader_fullLight->use();
	}else if(im3dOverrideShader)
		im3dOverrideShader->use();
	else
		im3dShader->use();

	if((flags & im3d::VERTEXUV) == 0)
		SetRenderStatePtr(TEXTURERASTER, nil);

#ifdef RW_GL_USE_VAOS
	glBindVertexArray(im2DVao);
#endif

	glBindBuffer(GL_ARRAY_BUFFER, vbo);
#ifndef RW_GL_USE_VAOS
	setAttribPointers(im3dattribDesc, 4);
#endif
	num3DVertices = numVertices;
}

void
im3DEnd(void)
{")
ps2x_librw_write("${PS2X_LIBRW_GL3_DIR}/src/gl/gl3immed.cpp" "${t}")

# cmake runs again when librw's own files change
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${PS2X_LIBRW_DIR}/src/gl/gl3immed.cpp" "${PS2X_LIBRW_DIR}/src/gl/gl3device.cpp" "${PS2X_LIBRW_DIR}/src/gl/glad/glad.c" "${PS2X_LIBRW_DIR}/src/gl/glad/glad.h")

file(GLOB PS2X_LIBRW_GL3_SRC
    "${PS2X_LIBRW_GL3_DIR}/src/*.cpp"
    "${PS2X_LIBRW_GL3_DIR}/src/d3d/*.cpp"
    "${PS2X_LIBRW_GL3_DIR}/src/gl/*.cpp"
    "${PS2X_LIBRW_GL3_DIR}/src/ps2/*.cpp"
    "${PS2X_LIBRW_GL3_DIR}/src/lodepng/lodepng.cpp"
)
list(APPEND PS2X_LIBRW_GL3_SRC "${PS2X_LIBRW_GL3_DIR}/src/gl/glad/glad.c")
