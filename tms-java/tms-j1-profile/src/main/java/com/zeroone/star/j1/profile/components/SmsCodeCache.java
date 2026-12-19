package com.zeroone.star.j1.profile.components;

import lombok.extern.slf4j.Slf4j;
import org.springframework.beans.factory.ObjectProvider;
import org.springframework.data.redis.core.StringRedisTemplate;
import org.springframework.stereotype.Component;

import java.security.SecureRandom;
import java.time.Duration;
import java.util.List;
import java.util.Map;
import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.TimeUnit;

/**
 * <p>
 * 描述：短信验证码缓存
 * <p>
 * 负责四件事：生成 6 位数字验证码、保存 5 分钟有效期、限制 60 秒内不可重复发送、
 * 累计校验失败次数供上层做次数上限。
 * 存储优先使用 Redis（多实例部署时天然共享），当 Redis 未配置或不可用时
 * 自动降级为进程内缓存，并每 30 秒自动探活重连；降级期间重启会丢失验证码，
 * 且多实例之间不共享，仅适合本地调试。
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j1-MYFeng66
 * @version 1.0.0
 */
@Slf4j
@Component
public class SmsCodeCache {

    /**
     * 验证码有效期（秒）
     */
    public static final int CODE_TTL_SECONDS = 300;

    /**
     * 两次发送的最小间隔（秒）
     */
    public static final int RESEND_INTERVAL_SECONDS = 60;

    /**
     * Redis 失效后重新探测的间隔（秒）
     * <p>
     * 降级不是永久的：每隔该间隔放行一次真实调用去探活，
     * 探活成功即自动切回 Redis，避免 Redis 恢复后仍长期跑在本地缓存上。
     * </p>
     */
    public static final int RETRY_INTERVAL_SECONDS = 30;

    private static final String CODE_KEY_PREFIX = "tms:profile:sms:code:";

    private static final String SENT_KEY_PREFIX = "tms:profile:sms:sent:";

    private static final String FAIL_KEY_PREFIX = "tms:profile:sms:fail:";

    private static final SecureRandom RANDOM = new SecureRandom();

    private final StringRedisTemplate redisTemplate;

    /**
     * 本地降级缓存：key 为「场景:手机号」
     */
    private final Map<String, LocalEntry> localCache = new ConcurrentHashMap<>();

    /**
     * 本地降级缓存中的验证码错误次数：key 为「场景:手机号」
     */
    private final Map<String, Integer> localFailCount = new ConcurrentHashMap<>();

    /**
     * Redis 是否可用，一旦探测失败就固定走本地缓存，避免每次请求都去试连
     */
    private volatile boolean redisReady = true;

    /**
     * 下次允许重新探测 Redis 的时间点（毫秒）
     */
    private volatile long redisRetryAtMillis = 0L;

    public SmsCodeCache(ObjectProvider<StringRedisTemplate> redisProvider) {
        this.redisTemplate = redisProvider.getIfAvailable();
        if (this.redisTemplate == null) {
            this.redisReady = false;
            log.warn("未注入 StringRedisTemplate，短信验证码使用本地缓存（重启失效）");
        }
    }

    /**
     * 生成 6 位数字验证码
     *
     * @return 形如 382941 的验证码
     */
    public String generateCode() {
        return String.format("%06d", RANDOM.nextInt(1_000_000));
    }

    /**
     * 保存验证码并记录本次发送时间
     *
     * @param scene 业务场景，如 change-phone
     * @param phone 手机号
     * @param code  验证码
     */
    public void saveCode(String scene, String phone, String code) {
        if (useRedis()) {
            try {
                redisTemplate.opsForValue().set(codeKey(scene, phone), code, Duration.ofSeconds(CODE_TTL_SECONDS));
                redisTemplate.opsForValue().set(sentKey(scene, phone), "1", Duration.ofSeconds(RESEND_INTERVAL_SECONDS));
                return;
            } catch (Exception e) {
                fallbackToLocal("保存验证码", e);
            }
        }
        localCache.put(cacheKey(scene, phone), new LocalEntry(code, RESEND_INTERVAL_SECONDS));
    }

    /**
     * 读取验证码
     *
     * @param scene 业务场景
     * @param phone 手机号
     * @return 验证码，不存在或已过期返回 null
     */
    public String getCode(String scene, String phone) {
        if (useRedis()) {
            try {
                return redisTemplate.opsForValue().get(codeKey(scene, phone));
            } catch (Exception e) {
                fallbackToLocal("读取验证码", e);
            }
        }
        LocalEntry entry = localCache.get(cacheKey(scene, phone));
        if (entry == null || entry.isExpired()) {
            localCache.remove(cacheKey(scene, phone));
            return null;
        }
        return entry.code;
    }

    /**
     * 删除验证码（校验通过或校验失败次数过多时调用，防止重复使用）
     *
     * @param scene 业务场景
     * @param phone 手机号
     */
    public void removeCode(String scene, String phone) {
        if (useRedis()) {
            try {
                redisTemplate.delete(List.of(codeKey(scene, phone), sentKey(scene, phone)));
                return;
            } catch (Exception e) {
                fallbackToLocal("删除验证码", e);
            }
        }
        localCache.remove(cacheKey(scene, phone));
    }

    /**
     * 记录一次验证码校验失败
     * <p>
     * 6 位数字只有一百万种组合，若不做次数限制，5 分钟有效期内可被穷举。
     * 计数与验证码同生命周期（300 秒），校验成功或取号重置时清零。
     * </p>
     *
     * @param scene 业务场景
     * @param phone 手机号
     * @return 累计失败次数
     */
    public int recordFailure(String scene, String phone) {
        if (useRedis()) {
            try {
                Long count = redisTemplate.opsForValue().increment(failKey(scene, phone));
                // 首次失败时设置与验证码一致的有效期，避免计数键长期残留
                if (count != null && count == 1L) {
                    redisTemplate.expire(failKey(scene, phone), Duration.ofSeconds(CODE_TTL_SECONDS));
                }
                return count == null ? 1 : count.intValue();
            } catch (Exception e) {
                fallbackToLocal("记录验证码失败次数", e);
            }
        }
        return localFailCount.merge(cacheKey(scene, phone), 1, Integer::sum);
    }

    /**
     * 清空验证码失败次数（校验成功或验证码作废时调用）
     */
    public void clearFailures(String scene, String phone) {
        if (useRedis()) {
            try {
                redisTemplate.delete(failKey(scene, phone));
                return;
            } catch (Exception e) {
                fallbackToLocal("清空验证码失败次数", e);
            }
        }
        localFailCount.remove(cacheKey(scene, phone));
    }

    /**
     * 距离允许再次发送还需等待的秒数
     *
     * @param scene 业务场景
     * @param phone 手机号
     * @return 剩余秒数，0 表示可以立即发送
     */
    public long getResendRemainSeconds(String scene, String phone) {
        if (useRedis()) {
            try {
                Long expire = redisTemplate.getExpire(sentKey(scene, phone), TimeUnit.SECONDS);
                return expire == null || expire < 0 ? 0 : expire;
            } catch (Exception e) {
                fallbackToLocal("查询发送间隔", e);
            }
        }
        LocalEntry entry = localCache.get(cacheKey(scene, phone));
        return entry == null ? 0 : entry.remainSeconds();
    }

    /**
     * 是否继续使用 Redis
     * <p>
     * 降级后每 {@link #RETRY_INTERVAL_SECONDS} 秒放行一次探活：
     * 到点先把标记置回可用，再由上层调用去试；失败会被 {@link #fallbackToLocal} 重新压下，
     * 因此不会出现「每次请求都去试连」的抖动，也能在 Redis 恢复后自动切回。
     * </p>
     */
    private boolean useRedis() {
        if (redisTemplate == null) {
            return false;
        }
        if (redisReady) {
            return true;
        }
        if (System.currentTimeMillis() >= redisRetryAtMillis) {
            redisReady = true;
            log.info("重新探测 Redis 可用性");
            return true;
        }
        return false;
    }

    /**
     * Redis 异常后切到本地缓存，并安排下一次探活时间
     */
    private void fallbackToLocal(String action, Exception e) {
        redisReady = false;
        redisRetryAtMillis = System.currentTimeMillis() + RETRY_INTERVAL_SECONDS * 1000L;
        log.warn("{}时 Redis 不可用（{}），改用本地缓存，{} 秒后自动重试",
                action, e.getMessage(), RETRY_INTERVAL_SECONDS);
    }

    private String codeKey(String scene, String phone) {
        return CODE_KEY_PREFIX + scene + ":" + phone;
    }

    private String sentKey(String scene, String phone) {
        return SENT_KEY_PREFIX + scene + ":" + phone;
    }

    private String failKey(String scene, String phone) {
        return FAIL_KEY_PREFIX + scene + ":" + phone;
    }

    private String cacheKey(String scene, String phone) {
        return scene + ":" + phone;
    }

    /**
     * 本地缓存条目，同时承担验证码与重发间隔两个职责
     */
    private static final class LocalEntry {

        private final String code;

        private final long expireAtMillis;

        private final long sentAtMillis;

        private LocalEntry(String code, int resendSeconds) {
            this.code = code;
            this.sentAtMillis = System.currentTimeMillis();
            this.expireAtMillis = this.sentAtMillis + CODE_TTL_SECONDS * 1000L;
        }

        private boolean isExpired() {
            return System.currentTimeMillis() > expireAtMillis;
        }

        private long remainSeconds() {
            long remain = sentAtMillis + RESEND_INTERVAL_SECONDS * 1000L - System.currentTimeMillis();
            return remain <= 0 ? 0 : remain / 1000 + 1;
        }
    }
}
