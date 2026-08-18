import streamlit as st
import random
import time

# ============================================================
# SMART HOME CONTROLLER - PYTHON DASHBOARD
# ============================================================

st.set_page_config(
    page_title="Smart Home Controller",
    page_icon="🏠",
    layout="wide"
)

# ============================================================
# SESSION STATE
# ============================================================

if "light" not in st.session_state:
    st.session_state.light = False

if "fan" not in st.session_state:
    st.session_state.fan = False

if "security" not in st.session_state:
    st.session_state.security = False

if "temperature" not in st.session_state:
    st.session_state.temperature = 29.0

if "motion" not in st.session_state:
    st.session_state.motion = False

if "room_dark" not in st.session_state:
    st.session_state.room_dark = True

# ============================================================
# HEADER
# ============================================================

st.title("🏠 Smart Home Controller")

st.caption(
    "ESP32-Based Embedded Home Automation Monitoring Dashboard"
)

st.divider()

# ============================================================
# SIDEBAR
# ============================================================

st.sidebar.header("🎛️ Manual Controls")

if st.sidebar.button("💡 Toggle Light"):
    st.session_state.light = not st.session_state.light

if st.sidebar.button("🌀 Toggle Fan"):
    st.session_state.fan = not st.session_state.fan

st.sidebar.divider()

security = st.sidebar.toggle(
    "🔐 Security Mode",
    value=st.session_state.security
)

st.session_state.security = security

st.sidebar.divider()

st.sidebar.subheader("Simulation Controls")

temperature = st.sidebar.slider(
    "Temperature (°C)",
    min_value=15.0,
    max_value=40.0,
    value=st.session_state.temperature,
    step=0.5
)

st.session_state.temperature = temperature

motion = st.sidebar.toggle(
    "Motion Detected",
    value=st.session_state.motion
)

st.session_state.motion = motion

dark_room = st.sidebar.toggle(
    "Dark Room",
    value=st.session_state.room_dark
)

st.session_state.room_dark = dark_room

# ============================================================
# AUTOMATION LOGIC
# ============================================================

# Automatic light
if not st.session_state.security:

    if st.session_state.motion and st.session_state.room_dark:
        st.session_state.light = True

    elif not st.session_state.motion:
        st.session_state.light = False


# Automatic fan
if st.session_state.temperature >= 30:
    st.session_state.fan = True

elif st.session_state.temperature <= 28:
    st.session_state.fan = False


# Security alert
intruder_alert = (
    st.session_state.security
    and st.session_state.motion
)

# ============================================================
# STATUS CARDS
# ============================================================

col1, col2, col3, col4 = st.columns(4)

with col1:
    st.metric(
        "🌡️ Temperature",
        f"{st.session_state.temperature:.1f} °C"
    )

with col2:
    motion_status = (
        "Detected"
        if st.session_state.motion
        else "Clear"
    )

    st.metric(
        "🚶 Motion",
        motion_status
    )

with col3:
    light_status = (
        "ON"
        if st.session_state.light
        else "OFF"
    )

    st.metric(
        "💡 Light",
        light_status
    )

with col4:
    fan_status = (
        "ON"
        if st.session_state.fan
        else "OFF"
    )

    st.metric(
        "🌀 Fan",
        fan_status
    )

# ============================================================
# SYSTEM STATUS
# ============================================================

st.divider()

left, right = st.columns(2)

with left:

    st.subheader("🏠 Room Status")

    if st.session_state.room_dark:
        st.warning("🌙 Room is DARK")
    else:
        st.success("☀️ Room is BRIGHT")

    if st.session_state.motion:
        st.error("🚶 Motion DETECTED")
    else:
        st.success("✓ No Motion Detected")

with right:

    st.subheader("🔐 Security Status")

    if intruder_alert:

        st.error(
            "🚨 INTRUDER ALERT!"
        )

        st.warning(
            "Motion detected while security mode is enabled."
        )

    elif st.session_state.security:

        st.warning(
            "🔒 Security System ARMED"
        )

    else:

        st.success(
            "🟢 Security System SAFE"
        )

# ============================================================
# APPLIANCE STATUS
# ============================================================

st.divider()

st.subheader("⚡ Appliance Control")

col1, col2, col3 = st.columns(3)

with col1:

    st.write("### 💡 Room Light")

    if st.session_state.light:
        st.success("LIGHT ON")
    else:
        st.info("LIGHT OFF")

with col2:

    st.write("### 🌀 Fan")

    if st.session_state.fan:
        st.success("FAN ON")
    else:
        st.info("FAN OFF")

with col3:

    st.write("### 🔊 Security Alarm")

    if intruder_alert:
        st.error("ALARM ACTIVE")
    else:
        st.info("ALARM OFF")

# ============================================================
# SENSOR INFORMATION
# ============================================================

st.divider()

st.subheader("📡 Sensor Monitoring")

sensor_col1, sensor_col2, sensor_col3 = st.columns(3)

with sensor_col1:

    st.write("**PIR Motion Sensor**")

    if st.session_state.motion:
        st.error("MOTION DETECTED")
    else:
        st.success("NO MOTION")

with sensor_col2:

    st.write("**LDR Light Sensor**")

    if st.session_state.room_dark:
        st.warning("DARK")
    else:
        st.success("BRIGHT")

with sensor_col3:

    st.write("**DHT22 Temperature Sensor**")

    st.info(
        f"{st.session_state.temperature:.1f} °C"
    )

# ============================================================
# AUTOMATION RULES
# ============================================================

st.divider()

st.subheader("⚙️ Automation Rules")

st.markdown(
    """
    **Automatic Light**
    
    Motion detected + Dark room → **Light ON**
    
    **Automatic Fan**
    
    Temperature ≥ 30°C → **Fan ON**
    
    Temperature ≤ 28°C → **Fan OFF**
    
    **Security**
    
    Security enabled + Motion detected → **Intruder Alert**
    """
)

# ============================================================
# FOOTER
# ============================================================

st.divider()

st.caption(
    "Smart Home Controller | ESP32 | Embedded Systems | Python Dashboard"
)