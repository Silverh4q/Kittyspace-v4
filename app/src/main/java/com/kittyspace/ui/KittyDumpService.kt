package com.kittyspace.ui

import android.app.Service
import android.content.Intent
import android.os.IBinder

class KittyDumpService : Service() {
    override fun onBind(intent: Intent?): IBinder? = null
}
