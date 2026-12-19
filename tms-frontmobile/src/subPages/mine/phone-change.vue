<script lang="ts" setup>
import PhoneForm from './components/phone-form.vue'

definePage({ name: 'phone-change', style: { navigationBarTitleText: '更换手机号' } })
</script>

<template>
  <phone-form change />
</template>
