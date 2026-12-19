<script lang="ts" setup>
import { onMounted, ref } from 'vue'

defineProps({
  /** 标题 */
  title: {
    type: String,
    default: '请输入标题',
  },
  /** 副标题 */
  subtitle: {
    type: String,
    default: '',
  },
  /** 是否显示返回按钮 */
  showBack: {
    type: Boolean,
    default: true,
  },
})

const isAnimated = ref(false)

onMounted(() => {
  // 组件挂载后触发动画
  setTimeout(() => {
    isAnimated.value = true
  }, 100)
})
// 返回按钮点击事件
function goBack() {
  uni.navigateBack()
}
</script>

<template>
  <view class="title-container" :class="{ 'title-animated': isAnimated }">
    <!-- 背景装饰元素 -->
    <view class="bg-element bg-element-1" />
    <view class="bg-element bg-element-2" />
    <view class="bg-element bg-element-3" />
    <!-- 返回按钮 -->
    <view v-if="showBack" class="back-btn" @click="goBack">
      <wd-icon name="arrow-left" color="white" size="30" />
    </view>
    <!-- 主标题 -->
    <view class="title-content">
      <view class="brand-badge">
        <view class="brand-core" />
        <view class="brand-orbit">
          <view class="brand-satellite" />
        </view>
      </view>
      <wd-text :text="title" color="white" size="30px" weight="bold" class="title-text" />
      <wd-text v-if="subtitle" :text="subtitle" color="rgba(255,255,255,0.86)" size="14px" class="subtitle-text" />
    </view>
    <!-- 标题装饰线 -->
    <view class="title-underline" />
    <!-- 粒子效果 -->
    <view class="particles">
      <view
        v-for="i in 15" :key="i" class="particle" :style="{
          left: `${Math.random() * 100}%`,
          animationDelay: `${Math.random() * 2}s`,
          width: `${Math.random() * 6 + 2}px`,
          height: `${Math.random() * 6 + 2}px`,
          opacity: Math.random() * 0.7 + 0.3,
        }"
      />
    </view>
  </view>
</template>

<style scoped>
/* 移动动画 */
@keyframes movebackbtn {
  0% {
    transform: translateX(0) scale(1);
  }

  100% {
    transform: translateX(-5px) scale(1.1);
  }
}

.back-btn {
  position: absolute;
  left: 5px;
  top: 5px;
  width: 40px;
  height: 40px;
  z-index: 999;
  border-radius: 999px;
  background: rgba(255, 255, 255, 0.12);
  border: 1px solid rgba(255, 255, 255, 0.18);
  backdrop-filter: blur(10px);
  -webkit-backdrop-filter: blur(10px);
  display: flex;
  align-items: center;
  justify-content: center;

  .wd-icon {
    animation: movebackbtn 1s ease-in-out infinite alternate;
  }
}

.title-container {
  position: relative;
  display: flex;
  justify-content: center;
  align-items: center;
  height: 180px;
  background:
    radial-gradient(120px 120px at 18% 30%, rgba(255, 255, 255, 0.25), rgba(255, 255, 255, 0) 60%),
    radial-gradient(160px 160px at 80% 20%, rgba(56, 189, 248, 0.35), rgba(56, 189, 248, 0) 60%),
    linear-gradient(180deg, #0ea5e9 0%, var(--wot-primary-6) 100%);
  overflow: hidden;
  transition: all 0.8s cubic-bezier(0.175, 0.885, 0.32, 1.275);
  transform: translateY(20px);
  opacity: 0;
}

.title-animated {
  transform: translateY(0);
  opacity: 1;
}

.title-container::before {
  content: '';
  position: absolute;
  top: 0;
  left: 0;
  right: 0;
  bottom: 0;
  background: linear-gradient(45deg,
      transparent 30%,
      rgba(255, 255, 255, 0.1) 50%,
      transparent 70%);
  background-size: 200% 200%;
  animation: shimmer 3s infinite linear;
  z-index: 1;
}

.title-content {
  position: relative;
  z-index: 3;
  padding: 20px;
  text-align: center;
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 10px;
}

.title-text {
  position: relative;
  display: inline-block;
  text-shadow: 0 2px 10px rgba(0, 0, 0, 0.2);
  letter-spacing: 1px;
  animation: textGlow 2s ease-in-out infinite alternate;
}

.subtitle-text {
  opacity: 0;
  transform: translateY(6px);
  transition: all 0.6s ease;
}

.title-animated .subtitle-text {
  opacity: 1;
  transform: translateY(0);
}

.brand-badge {
  width: 56px;
  height: 56px;
  position: relative;
  border-radius: 999px;
  background: rgba(255, 255, 255, 0.12);
  border: 1px solid rgba(255, 255, 255, 0.18);
  backdrop-filter: blur(10px);
  -webkit-backdrop-filter: blur(10px);
  box-shadow: 0 16px 34px rgba(0, 0, 0, 0.18);
}

.brand-core {
  position: absolute;
  left: 50%;
  top: 50%;
  width: 34px;
  height: 34px;
  border-radius: 999px;
  transform: translate(-50%, -50%);
  background: radial-gradient(circle at 30% 30%, rgba(255, 255, 255, 0.95), rgba(255, 255, 255, 0.1) 22%, rgba(56, 189, 248, 0.95) 52%, var(--wot-primary-6) 100%);
  box-shadow: 0 10px 20px rgba(37, 99, 235, 0.35);
}

.brand-orbit {
  position: absolute;
  left: 50%;
  top: 50%;
  width: 46px;
  height: 46px;
  transform: translate(-50%, -50%);
  border-radius: 999px;
  animation: orbit-rotate 1.8s linear infinite;
}

.brand-satellite {
  position: absolute;
  left: 50%;
  top: 50%;
  width: 8px;
  height: 8px;
  border-radius: 999px;
  transform: translate(-50%, -50%) translateX(23px);
  background: radial-gradient(circle at 30% 30%, #fff, rgba(255, 255, 255, 0.25) 55%, rgba(56, 189, 248, 0.85) 100%);
  box-shadow: 0 4px 10px rgba(56, 189, 248, 0.45);
}

.brand-satellite::before {
  content: '';
  position: absolute;
  left: -18px;
  top: 50%;
  width: 18px;
  height: 8px;
  transform: translateY(-50%);
  background: linear-gradient(90deg, rgba(56, 189, 248, 0), rgba(56, 189, 248, 0.55));
  filter: blur(2px);
  opacity: 0.9;
}

.title-text::after {
  content: '';
  position: absolute;
  bottom: -8px;
  left: 50%;
  transform: translateX(-50%);
  width: 0;
  height: 3px;
  background: rgba(255, 255, 255, 0.8);
  border-radius: 2px;
  transition: width 0.5s ease;
}

.title-container:hover .title-text::after {
  width: 100%;
}

.title-underline {
  position: absolute;
  bottom: 20px;
  left: 50%;
  transform: translateX(-50%) scaleX(0);
  width: 80%;
  height: 2px;
  background: linear-gradient(90deg, transparent, rgba(255, 255, 255, 0.8), transparent);
  border-radius: 1px;
  animation: underlineReveal 1s ease-out 0.5s forwards;
}

/* 背景装饰元素 */
.bg-element {
  position: absolute;
  border-radius: 50%;
  background: rgba(255, 255, 255, 0.1);
  z-index: 1;
}

.bg-element-1 {
  top: -50px;
  right: -30px;
  width: 150px;
  height: 150px;
  animation: floatElement 20s infinite linear;
}

.bg-element-2 {
  bottom: -60px;
  left: -40px;
  width: 180px;
  height: 180px;
  animation: floatElement 25s infinite linear reverse;
}

.bg-element-3 {
  top: 50%;
  left: 20%;
  width: 80px;
  height: 80px;
  animation: floatElement 15s infinite linear;
  background: rgba(255, 255, 255, 0.05);
}

/* 粒子效果 */
.particles {
  position: absolute;
  top: 0;
  left: 0;
  width: 100%;
  height: 100%;
  pointer-events: none;
  z-index: 2;
}

.particle {
  position: absolute;
  background: rgba(255, 255, 255, 0.6);
  border-radius: 50%;
  animation: floatParticle 8s infinite linear;
}

/* 动画定义 */
@keyframes shimmer {
  0% {
    background-position: -200% -200%;
  }

  100% {
    background-position: 200% 200%;
  }
}

@keyframes textGlow {
  0% {
    text-shadow: 0 2px 10px rgba(0, 0, 0, 0.2),
      0 0 20px rgba(255, 255, 255, 0.3);
  }

  100% {
    text-shadow: 0 2px 15px rgba(0, 0, 0, 0.3),
      0 0 30px rgba(255, 255, 255, 0.5),
      0 0 40px rgba(255, 255, 255, 0.3);
  }
}

@keyframes underlineReveal {
  0% {
    transform: translateX(-50%) scaleX(0);
    opacity: 0;
  }

  50% {
    opacity: 0.5;
  }

  100% {
    transform: translateX(-50%) scaleX(1);
    opacity: 1;
  }
}

@keyframes floatElement {
  0% {
    transform: translate(0, 0) rotate(0deg);
  }

  25% {
    transform: translate(20px, 20px) rotate(90deg);
  }

  50% {
    transform: translate(0, 40px) rotate(180deg);
  }

  75% {
    transform: translate(-20px, 20px) rotate(270deg);
  }

  100% {
    transform: translate(0, 0) rotate(360deg);
  }
}

@keyframes floatParticle {
  0% {
    transform: translateY(200px) rotate(0deg);
    opacity: 0;
  }

  10% {
    opacity: 1;
  }

  90% {
    opacity: 1;
  }

  100% {
    transform: translateY(-100px) rotate(360deg);
    opacity: 0;
  }
}

@keyframes orbit-rotate {
  0% {
    transform: translate(-50%, -50%) rotate(0deg);
  }
  100% {
    transform: translate(-50%, -50%) rotate(360deg);
  }
}

/* 悬停效果 */
.title-container:hover .bg-element-1 {
  animation-duration: 15s;
}

.title-container:hover .bg-element-2 {
  animation-duration: 20s;
}

/* 响应式调整 */
@media (max-width: 768px) {
  .title-container {
    height: 160px;
  }

  .title-text {
    font-size: 24px;
  }

  .bg-element-1,
  .bg-element-2,
  .bg-element-3 {
    display: none;
    /* 在移动端隐藏大元素以提升性能 */
  }

  .particle {
    animation-duration: 6s;
  }
}

/* 暗色主题适配 */
@media (prefers-color-scheme: dark) {
  .title-container {
    background: linear-gradient(to bottom, #0066cc 0%, #003366 100%);
  }

  .title-text {
    text-shadow: 0 2px 8px rgba(0, 0, 0, 0.5);
  }

  .particle {
    background: rgba(255, 255, 255, 0.4);
  }
}

/* 加载时的骨架屏效果 */
.title-container:not(.title-animated) {
  background: linear-gradient(90deg, #e0e0e0 25%, #f0f0f0 50%, #e0e0e0 75%);
  background-size: 200% 100%;
  animation: loading 1.5s infinite;
}

@keyframes loading {
  0% {
    background-position: 200% 0;
  }

  100% {
    background-position: -200% 0;
  }
}
</style>
