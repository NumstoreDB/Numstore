package com.numstore;

import static org.junit.jupiter.api.Assertions.*;

import java.nio.file.Path;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;

class NumstoreTest {
  @Test
  void openAndClose(@TempDir Path tempDir) {
    String dbPath = tempDir.resolve("test.ns").toString();
    try (Database db = Database.open(dbPath)) {
      assertTrue(db.getAllVars(null).isEmpty());
    }
  }
}
