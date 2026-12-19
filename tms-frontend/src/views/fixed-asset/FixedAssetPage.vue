<template>
  <AssetWorkbench :key="module.path" :module="module" />
</template>

<script setup lang="ts">
import AssetWorkbench from './AssetWorkbench.vue'
import type { AssetModule } from './modules'

defineProps<{ module: AssetModule }>()
</script>
