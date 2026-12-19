package com.zeroone.star.j8.transitcost.utils;

import com.zeroone.star.project.query.j8.transitcost.CostSubjectQuery;
import jakarta.annotation.PostConstruct;
import org.springframework.data.redis.core.StringRedisTemplate;
import org.springframework.stereotype.Component;

/**
 * 用于在费用科目的操作中构建redisKey
 * @author smartass
 * @version 1.0
 */
@Component
public class CostSubjectRedisKeyBuilder {

    private final StringRedisTemplate template;

    /** 用于缓存版本号，便于进行新增删除修改等操作后，对缓存进行清理 */
    private static final String VERSION = "transitcost:cost_category:version";

    public CostSubjectRedisKeyBuilder(StringRedisTemplate stringRedisTemplate){
        template = stringRedisTemplate;
    }

    /** 对版本号进行初始化，初始值为1 */
    @PostConstruct
    public void versionInit(){
        template.opsForValue().setIfAbsent(VERSION, "1");
    }

    /** 获取当前缓存版本号
     * @return 缓存版本号
     */
    public String getVersion(){
        String version = template.opsForValue().get(VERSION);
        if(version == null) return "1";
        return version;
    }

    /**
     * 版本号在新增、删除、修改操作后的自增
     */
    public void versionIncrement() {
        template.opsForValue().increment(VERSION);
    }

    /**
     * 用于构建分页+查询的redisKey
     * @param query
     * @return redisKey
     */
    public String buildRedisKey(CostSubjectQuery query) {
        String version = template.opsForValue().get(VERSION);
        if(version == null) version = "1";
        String PREFIX = "transitcost:cost_category:query:";
        String name = query.getCategoryName() == null ? "" : query.getCategoryName();
        Integer type = query.getCostType() == null ? -1 : query.getCostType();
        Integer mode = query.getPayMode() == null ? -1 : query.getPayMode();
        return PREFIX + "name_" + name + ":type_" + type + ":mode_" + mode + query.getPageIndex() + ":" + query.getPageSize() + ":" + version;
    }
}
