package com.zeroone.star.j8.receivable.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j8.receivable.entity.TSerialNumber;
import org.apache.ibatis.annotations.Param;

import java.time.LocalDateTime;

/**
 * <p>
 * 单号生成器 Mapper 接口
 * </p>
 *
 * @author Featherwit022
 * @since 2026-11-23
 */
public interface TSerialNumberMapper extends BaseMapper<TSerialNumber> {

    /**
     * 按业务名称取单号规则并加行锁，保证并发取号不重号
     *
     * @param businessName 业务名称
     * @return 单号规则，没有则返回 null
     */
    TSerialNumber selectByBusinessNameForUpdate(@Param("businessName") String businessName);

    /**
     * 回写最新序号与取号时间
     *
     * @param serialNumberId 规则ID
     * @param lastNumber     本次生成的序号
     * @param lastTime       本次取号时间
     * @return 更新行数
     */
    int updateLastNumber(@Param("serialNumberId") Long serialNumberId,
                         @Param("lastNumber") Long lastNumber,
                         @Param("lastTime") LocalDateTime lastTime);
}