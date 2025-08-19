# Sistema Automatizado de Riego para Tomates Cherry

Este proyecto implementa un **sistema de riego inteligente** orientado a optimizar el uso del agua en el cultivo de tomates cherry. Utiliza un **sensor de humedad de suelo** y un **sensor DHT22** (temperatura y humedad ambiental), conectados a un **ESP32 con módulo Sigfox**, lo que permite el **monitoreo remoto** del cultivo.  

Cuando existe acceso a **WiFi**, los datos pueden visualizarse en **ThingSpeak** en tiempo real. En caso contrario, el sistema opera de forma **local y autónoma**, ejecutando el riego según la etapa de crecimiento y los niveles de humedad requeridos por la planta.

---

## Características principales
- Monitoreo en tiempo real de humedad de suelo y ambiente.  
- Comunicación remota vía **Sigfox** y visualización en **ThingSpeak**.  
- Riego automatizado según etapa de crecimiento del cultivo.  
- Operación autónoma incluso sin acceso a internet.  
- Uso eficiente y sostenible del recurso hídrico.  

---

## Hardware utilizado
- ESP32 + módulo Sigfox  
- Sensor de humedad de suelo  
- Sensor DHT22 (temperatura y humedad ambiente)  
- Electroválvula o bomba de agua de 12 V  
- Fuente de alimentación  
- Mangueras y accesorios de riego  

---

## Software y herramientas
- Arduino IDE / PlatformIO  
- ThingSpeak (para visualización de datos)  
- Librerías ESP32 + DHT22 + Sigfox  
- Git/GitHub para control de versiones  

---

## Resultados esperados
- Reducción del estrés hídrico en plantas de tomate cherry.  
- Uso más eficiente del agua en la agricultura a pequeña escala.  
- Disminución de costos operativos y mayor productividad.  
- Impacto positivo en sostenibilidad ambiental.  

---

## Referencia académica
El desarrollo se inspira en el estudio:  
**Oliveira et al. (2023)** – *“Horticultural Performance of Greenhouse Cherry Tomatoes Irrigated Automatically Based on Soil Moisture Sensor Readings”*.

---

