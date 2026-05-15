package com.geo.locationupdates

import android.app.NotificationChannel
import android.app.NotificationManager
import android.app.Service
import android.content.Intent
import android.os.IBinder
import androidx.core.app.NotificationCompat
import com.google.android.gms.location.LocationServices
import kotlinx.coroutines.CoroutineScope
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.SupervisorJob
import kotlinx.coroutines.cancel
import kotlinx.coroutines.flow.launchIn
import kotlinx.coroutines.flow.onEach
import retrofit2.Retrofit
import retrofit2.converter.gson.GsonConverterFactory
import retrofit2.http.Body
import retrofit2.http.POST

data class LocationPayload(val latitude: Double, val longitude: Double)

interface LocationApiService {
    @POST("update-location")
    suspend fun sendLocation(@Body payload: LocationPayload)
}

class LocationService : Service() {

    private val serviceScope = CoroutineScope(SupervisorJob() + Dispatchers.IO)
    private lateinit var locationManager: LocationManager
    
    private val retrofit = Retrofit.Builder()
        .baseUrl("https://lifter-traffic-obstacle.ngrok-free.dev")
        .addConverterFactory(GsonConverterFactory.create())
        .build()

    private val apiService = retrofit.create(LocationApiService::class.java)

    override fun onBind(p0: Intent?): IBinder? {
        return null
    }

    override fun onCreate() {
        super.onCreate()
        locationManager = LocationManager(
            fusedLocationProviderClient = LocationServices.getFusedLocationProviderClient(applicationContext),
        )
    }

    override fun onStartCommand(intent: Intent?, flags: Int, startId: Int): Int {
        when (intent?.action) {
            ACTION_START -> start()
            ACTION_STOP -> stop()
        }
        return super.onStartCommand(intent, flags, startId)
    }

    private fun start() {
        val notificationManager = getSystemService(NOTIFICATION_SERVICE) as NotificationManager
        val channelId = "location"
        
        val channel = NotificationChannel(
            channelId,
            "Location Updates",
            NotificationManager.IMPORTANCE_LOW
        )
        notificationManager.createNotificationChannel(channel)

        val notification = NotificationCompat.Builder(this, channelId)
            .setContentTitle("Tracking location...")
            .setContentText("Location updates are active in the background")
            .setSmallIcon(R.drawable.ic_launcher_foreground) // Ensure this exists or use another icon
            .setOngoing(true)

        locationManager.locationUpdates()
            .onEach { location ->
                val lat = location?.latitude?.toString() ?: "Unknown"
                val long = location?.longitude?.toString() ?: "Unknown"
                val updatedNotification = notification.setContentText(
                    "Location: ($lat, $long)"
                )
                notificationManager.notify(1, updatedNotification.build())
                
                // Send location to server
                location?.let {
                    try {
                        apiService.sendLocation(LocationPayload(it.latitude, it.longitude))
                    } catch (e: Exception) {
                        e.printStackTrace()
                    }
                }
            }
            .launchIn(serviceScope)

        startForeground(1, notification.build())
    }

    private fun stop() {
        stopForeground(STOP_FOREGROUND_REMOVE)
        stopSelf()
    }

    override fun onDestroy() {
        super.onDestroy()
        serviceScope.cancel()
    }

    companion object {
        const val ACTION_START = "ACTION_START"
        const val ACTION_STOP = "ACTION_STOP"
    }
}