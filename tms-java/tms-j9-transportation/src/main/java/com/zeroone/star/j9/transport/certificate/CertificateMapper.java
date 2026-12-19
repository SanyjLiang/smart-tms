package com.zeroone.star.j9.transport.certificate;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j9.transport.certificate.entity.ExpireReminderTimeDO;
import com.zeroone.star.j9.transport.certificate.entity.ExpiredCertificateDO;
import org.apache.ibatis.annotations.Insert;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;
import org.apache.ibatis.annotations.Update;

/**
 * 到期证件数据操作层（Mapper/DAO）
 * 业务板块：运输业务 / 到期证件
 *
 * <p>涉及两张表：</p>
 * <ul>
 *   <li>t_expired_certificate —— 到期证件汇总表，走 MyBatis-Plus 的 BaseMapper，不需要手写 SQL</li>
 *   <li>t_expire_reminder_time —— 到期提醒时间配置表（一企业一行，config 存整串 JSON），
 *       只有按企业查 / 新增 / 改配置三个固定动作，手写 SQL 比再开一个 Mapper 更省事</li>
 * </ul>
 *
 * <p>注意：这个接口原来是一个空 class（{@code @Mapper public class CertificateMapper {}}），
 * MyBatis 只认 interface，所以这里改成 interface 并继承 {@link BaseMapper}。</p>
 *
 * @author fengyishi
 */
@Mapper
public interface CertificateMapper extends BaseMapper<ExpiredCertificateDO> {

    /**
     * 查询某个企业最新的一条提醒时间配置。
     *
     * <p>表上的 idx_enterprise_id 是普通索引（不是唯一索引），所以理论上同一企业可能存在多行，
     * 这里按主键倒序取第一条（id 是雪花ID，越大越新）。</p>
     *
     * <p>SQL 里明确列出需要的列，不用 SELECT *。</p>
     *
     * @param enterpriseId 企业id（数据隔离字段）
     * @return 提醒配置记录，没有配置过时返回 null
     */
    @Select("SELECT id, enterprise_id, config, create_time, update_time "
            + "FROM t_expire_reminder_time "
            + "WHERE enterprise_id = #{enterpriseId} "
            + "ORDER BY id DESC LIMIT 1")
    ExpireReminderTimeDO selectReminderTimeByEnterpriseId(@Param("enterpriseId") Long enterpriseId);

    /**
     * 新增一条提醒时间配置（企业第一次保存设置时走这里）。
     *
     * <p>不使用 BaseMapper 的 insert，因为 BaseMapper 只认 ExpiredCertificateDO 这一张表；
     * 主键由调用方用雪花算法生成后传入。</p>
     *
     * @param record 待新增的记录
     * @return 影响行数
     */
    @Insert("INSERT INTO t_expire_reminder_time (id, enterprise_id, config, create_time, update_time) "
            + "VALUES (#{id}, #{enterpriseId}, #{config}, #{createTime}, #{updateTime})")
    int insertReminderTime(ExpireReminderTimeDO record);

    /**
     * 按主键更新提醒配置的 JSON 串。
     *
     * <p>只更新 config 和 update_time 两列，不动 create_time 和企业id。</p>
     *
     * @param record 至少包含 id、config、updateTime
     * @return 影响行数
     */
    @Update("UPDATE t_expire_reminder_time "
            + "SET config = #{config}, update_time = #{updateTime} "
            + "WHERE id = #{id}")
    int updateReminderTimeConfig(ExpireReminderTimeDO record);
}
