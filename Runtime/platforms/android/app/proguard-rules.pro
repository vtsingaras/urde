# Add project specific ProGuard rules here.
# Keep native methods
-keepclasseswithmembernames class * {
    native <methods>;
}

# Keep Metaforce classes
-keep class org.axiodl.metaforce.** { *; }
