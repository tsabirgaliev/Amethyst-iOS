package com.mojang.blaze3d.platform;

/**
 * iOS shim for Minecraft 26.x native-library bootstrap.
 *
 * The vanilla bootstrap loads JNA (5.19.1) to dlopen macOS-native libraries.
 * JNA's macOS jnilib cannot legally load in the iOS simulator (AMFI kills the
 * process with "Code Signature Invalid"), so skip that path and let LWJGL load
 * the iOS dylibs from java.library.path on demand.
 */
public final class NativeLibrariesBootstrap {
    private NativeLibrariesBootstrap() {
    }

    public static void loadLibraries() throws java.io.IOException {
        String libraryPath = System.getProperty("java.library.path");
        if (libraryPath != null && !libraryPath.isEmpty()) {
            System.setProperty("org.lwjgl.librarypath", libraryPath);
        }
        System.out.println("[NativeLibrariesBootstrap] iOS shim: lwjgl.librarypath=" + System.getProperty("org.lwjgl.librarypath"));
    }
}
