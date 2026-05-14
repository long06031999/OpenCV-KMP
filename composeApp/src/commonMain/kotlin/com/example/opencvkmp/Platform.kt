package com.example.opencvkmp

interface Platform {
    val name: String
}

expect fun getPlatform(): Platform