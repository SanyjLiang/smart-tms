package com.zeroone.star.project.components.cache;

import com.zeroone.star.project.constant.RedisConstant;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.data.redis.core.RedisTemplate;
import org.springframework.stereotype.Component;
import org.springframework.transaction.support.TransactionSynchronization;
import org.springframework.transaction.support.TransactionSynchronizationManager;

import java.util.Collection;
import java.util.List;
import java.util.Objects;

/**
 * 权限缓存失效组件。
 *
 * <p>角色或菜单关系变化后，只在事务成功提交后删除受影响用户的缓存，避免事务回滚时
 * 提前清缓存导致旧权限被重新写入。</p>
 */
@Slf4j
@Component
public class PermissionCacheEvictor {

    @Resource
    private RedisTemplate<String, Object> redisTemplate;

    public void evictAfterCommit(Collection<Long> userIds) {
        List<String> cacheKeys = userIds == null ? List.of() : userIds.stream()
                .filter(Objects::nonNull)
                .distinct()
                .map(userId -> RedisConstant.USER_INFO_PREFIX + userId)
                .toList();
        if (cacheKeys.isEmpty()) {
            return;
        }
        if (TransactionSynchronizationManager.isActualTransactionActive()) {
            TransactionSynchronizationManager.registerSynchronization(new TransactionSynchronization() {
                @Override
                public void afterCommit() {
                    evict(cacheKeys);
                }
            });
            return;
        }
        evict(cacheKeys);
    }

    private void evict(List<String> cacheKeys) {
        try {
            redisTemplate.delete(cacheKeys);
        } catch (Exception exception) {
            // 缓存删除失败不能反向影响已经提交的权限变更；缓存仍有 TTL 作为最终兜底。
            log.warn("删除受影响用户权限缓存失败，keys={}, reason={}", cacheKeys, exception.getMessage());
        }
    }
}
