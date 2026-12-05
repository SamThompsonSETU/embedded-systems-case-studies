<?xml version="1.0" encoding="ASCII"?>
<ResourceModel:App xmi:version="2.0" xmlns:xmi="http://www.omg.org/XMI" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xmlns:ResourceModel="http://www.infineon.com/Davex/Resource.ecore" name="CMSIS_RTOS" URI="http://resources/4.0.8/app/CMSIS_RTOS/0" description="The CMSIS_RTOS APP provides an adapter layer on top of specific RTOS &#xA;implantations to provide a standard CMSIS RTOS API." version="4.0.8" minDaveVersion="4.1.2" instanceLabel="CMSIS_RTOS_0" appLabel="">
  <properties singleton="true" provideInit="true" sharable="true"/>
  <requiredApps URI="http://resources/4.0.8/app/CMSIS_RTOS/0/ra_keil_rtx_impl" requiredAppName="CMSIS_RTOS_RTX" required="false"/>
  <requiredApps URI="http://resources/4.0.8/app/CMSIS_RTOS/0/ra_keil_rtx5_impl" requiredAppName="CMSIS_RTOS_RTX5" required="false"/>
  <requiredApps URI="http://resources/4.0.8/app/CMSIS_RTOS/0/ra_freertos_impl" requiredAppName="FREERTOS">
    <downwardMapList xsi:type="ResourceModel:App" href="../../FREERTOS/v4_1_12/FREERTOS_0.app#/"/>
  </requiredApps>
</ResourceModel:App>
