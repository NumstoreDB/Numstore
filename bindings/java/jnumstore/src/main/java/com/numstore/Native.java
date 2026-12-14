package com.numstore;

import java.io.IOException;
import java.io.InputStream;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardCopyOption;

final class Native {
  private static final String LIB_NAME = "numstore_jni";

  static {
    loadNative();
  }

  private static void loadNative() {
    String fileName = System.mapLibraryName(LIB_NAME);
    String resourcePath = "/META-INF/native/" + detectPlatform() + "/" + fileName;

    try (InputStream in = Native.class.getResourceAsStream(resourcePath)) {
      if (in == null) {
        System.loadLibrary(LIB_NAME);
        return;
      }

      String ext = fileName.substring(fileName.lastIndexOf('.'));
      Path tempFile = Files.createTempFile("numstore_jni-", ext);
      tempFile.toFile().deleteOnExit();

      Files.copy(in, tempFile, StandardCopyOption.REPLACE_EXISTING);
      System.load(tempFile.toAbsolutePath().toString());
    } catch (IOException e) {
      throw new ExceptionInInitializerError(e);
    }
  }

  private static String detectPlatform() {
    String osName = System.getProperty("os.name").toLowerCase();
    String archName = System.getProperty("os.arch").toLowerCase();

    String os = osName.contains("mac") ? "macos"
              : osName.contains("win") ? "windows"
              : "linux";
    String arch = (archName.equals("aarch64") || archName.equals("arm64")) ? "aarch64" : "x86_64";
    return os + "-" + arch;
  }

  private Native() {}

  // Lifecycle
  static native long open(String path);
  static native void close(long db);

  // Transactions
  static native long begin(long db);
  static native void commit(long db, long txn);
  static native void rollback(long db, long txn);

  // Global
  static native long[] getAllVars(long db, long txn);

  // Plans
  static native long planCreate(long db, String query);
  static native void planClose(long plan);
  static native void planExecute(long plan, long txn);
  static native long planGetVar(long plan, long txn);
  static native long planRead(long plan, long txn, byte[] dest, int offset, int len);
  static native byte[] planReadMalloc(long plan, long txn);
  static native long planWrite(long plan, long txn, byte[] src, int offset, int len);

  // Variables
  static native void varFree(long var);
  static native String varName(long var);
  static native long varLength(long var);
  static native long varTsize(long var);
  static native String varType(long var);
}
