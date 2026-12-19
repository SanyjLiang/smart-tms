package com.zeroone.star.sysmanager.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.sysmanager.entity.AreaDO;
import com.zeroone.star.sysmanager.entity.EnterpriseDO;
import org.apache.ibatis.annotations.Insert;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;
import org.apache.ibatis.annotations.Update;

import java.util.Collection;
import java.util.List;

public interface EnterpriseMapper extends BaseMapper<EnterpriseDO> {

    /**
     * 按企业名称或统一社会信用代码查询重复记录，只回主键与两个唯一性字段，命中一条即返回
     *
     * @param enterpriseName 企业名称
     * @param creditCode     统一社会信用代码
     * @return 重复的企业记录，无重复返回 null
     */
    @Select("SELECT enterprise_id, enterprise_name, unified_social_credit_code "
            + "FROM t_oa_enterprise "
            + "WHERE deleted_flag = 0 "
            + "AND (enterprise_name = #{enterpriseName} OR unified_social_credit_code = #{creditCode}) "
            + "LIMIT 1")
    EnterpriseDO selectDuplicate(@Param("enterpriseName") String enterpriseName,
                                 @Param("creditCode") String creditCode);

    /**
     * 按主键查询未删除的企业详情，显式列出详情页需要的全部列
     *
     * @param enterpriseId 企业ID
     * @return 企业数据，不存在或已删除返回 null
     */
    @Select("SELECT enterprise_id, enterprise_logo, enterprise_name, enterprise_short_name, platform_flag, "
            + "type, access_key, unified_social_credit_code, network_freight_transport_code, business_license, "
            + "contact, contact_phone, email, province, province_name, city, city_name, district, district_name, "
            + "address, website_name, bei_an_no, domain_name, website_desc, disabled_flag, create_user_name, "
            + "create_time, update_time "
            + "FROM t_oa_enterprise "
            + "WHERE enterprise_id = #{enterpriseId} AND deleted_flag = 0")
    EnterpriseDO selectDetailById(@Param("enterpriseId") Long enterpriseId);

    /**
     * 按地区编码批量查询地区，用于省市区合法性校验与名称回填
     *
     * @param codes 地区编码集合，最多三个
     * @return 命中的地区列表
     */
    @Select("<script>"
            + "SELECT area_code, parent_code, area_name, depth FROM t_area "
            + "WHERE area_code IN "
            + "<foreach collection='codes' item='code' open='(' separator=',' close=')'>#{code}</foreach>"
            + "</script>")
    List<AreaDO> selectByCodes(@Param("codes") Collection<Long> codes);

    /**
     * 记录一条操作日志，创建时间与更新时间由数据库默认值填充
     *
     * @param logId        日志ID
     * @param userId       操作人ID
     * @param userName     操作人
     * @param enterpriseId 目标企业ID
     * @param module       操作模块
     * @param content      操作内容
     * @param param        请求参数，密钥需脱敏
     * @return 影响行数
     */
    @Insert("INSERT INTO t_operate_log "
            + "(operate_log_id, operate_user_id, operate_user_name, enterprise_id, module, content, param, success_flag) "
            + "VALUES (#{logId}, #{userId}, #{userName}, #{enterpriseId}, #{module}, #{content}, #{param}, 1)")
    int insertAddLog(@Param("logId") Long logId,
                     @Param("userId") Long userId,
                     @Param("userName") String userName,
                     @Param("enterpriseId") Long enterpriseId,
                     @Param("module") String module,
                     @Param("content") String content,
                     @Param("param") String param);
    @Update("""
            UPDATE t_oa_enterprise
            SET deleted_flag = 1, update_time = CURRENT_TIMESTAMP
            WHERE enterprise_id = #{id} AND deleted_flag = 0 AND disabled_flag = 1
              AND NOT EXISTS (SELECT 1 FROM t_order WHERE enterprise_id = #{id})
              AND NOT EXISTS (SELECT 1 FROM t_order WHERE nft_enterprise_id = #{id})
              AND NOT EXISTS (SELECT 1 FROM t_waybill WHERE enterprise_id = #{id})
              AND NOT EXISTS (SELECT 1 FROM t_waybill WHERE nft_enterprise_id = #{id})
              AND NOT EXISTS (SELECT 1 FROM t_pay_order WHERE enterprise_id = #{id})
              AND NOT EXISTS (SELECT 1 FROM t_pay_order WHERE nft_enterprise_id = #{id})
              AND NOT EXISTS (SELECT 1 FROM t_receive_order WHERE enterprise_id = #{id})
            """)
    int softDeleteWithoutBusiness(@Param("id") Long id);

    @Select("SELECT area_name FROM t_area WHERE area_code = #{code} AND depth = #{depth}")
    String findAreaName(@Param("code") long code, @Param("depth") int depth);

}
