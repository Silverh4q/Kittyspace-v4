package com.kittyspace

import kotlinx.coroutines.flow.MutableStateFlow
import java.io.File

object KittyDumpManager {
    val logs = MutableStateFlow("")
    val isDumping = MutableStateFlow(false)
    val dumpSuccessFile = MutableStateFlow<File?>(null)
    val errorMessage = MutableStateFlow<String?>(null)
    fun addLog(msg: String) {}
    fun clear() {}
}
