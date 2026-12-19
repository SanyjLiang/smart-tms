package com.zeroone.star.sysmanager.service.impl;

import cn.hutool.core.bean.BeanUtil;
import cn.hutool.json.JSONUtil;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.em.EnterpriseAddDTO;
import com.zeroone.star.project.dto.j2.sm.em.EnterpriseUpdateDTO;
import com.zeroone.star.project.query.j2.sm.em.EnterpriseQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.em.EnterpriseDetailVO;
import com.zeroone.star.project.vo.j2.sm.em.EnterpriseListVO;
import com.zeroone.star.sysmanager.entity.AreaDO;
import com.zeroone.star.sysmanager.entity.EnterpriseDO;
import com.zeroone.star.sysmanager.mapper.EnterpriseMapper;
import com.zeroone.star.sysmanager.service.IEnterpriseService;
import jakarta.annotation.Resource;
import org.springframework.beans.BeanUtils;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Map;
import java.util.function.Function;
import java.util.stream.Collectors;

@Service
public class EnterpriseServiceImpl extends ServiceImpl<EnterpriseMapper, EnterpriseDO> implements IEnterpriseService {

    /**
     * 默认页码
     */
    private static final long DEFAULT_PAGE_INDEX=1L;


    /**
     * 默认每页条数
     */
    private static final long DEFAULT_PAGE_SIZE=10L;

    /**
     * 每页最大条数，防止一次拉全表
     */
    private static final long MAX_PAGE_SIZE=100L;

    /**
     * 操作模块名，与操作日志的 module 字段保持一致
     */
    private static final String LOG_MODULE = "企业管理";

    @Resource
    private EnterpriseMapper enterpriseMapper;

    @Resource
    private UserHolder userHolder;


    /**
     * 获取企业列表（条件+分页）
     * @param query 企业查询条件，含分页参数
     * @return
     */
    @Override
    public PageDTO<EnterpriseListVO> queryEnterprisePage(EnterpriseQuery query) {
        long pageIndex=query.getPageIndex()<=0?DEFAULT_PAGE_INDEX:query.getPageIndex();
        long pageSize=query.getPageSize()<=0?DEFAULT_PAGE_SIZE:query.getPageSize();
        if(pageSize>MAX_PAGE_SIZE){
            pageSize=MAX_PAGE_SIZE;
        }
        Page<EnterpriseDO> page = new Page<>(pageIndex, pageSize);
        LambdaQueryWrapper<EnterpriseDO> wrapper = new LambdaQueryWrapper<EnterpriseDO>()
                .select(EnterpriseDO::getEnterpriseId,
                        EnterpriseDO::getEnterpriseLogo,
                        EnterpriseDO::getEnterpriseName,
                        EnterpriseDO::getEnterpriseShortName,
                        EnterpriseDO::getPlatformFlag,
                        EnterpriseDO::getUnifiedSocialCreditCode,
                        EnterpriseDO::getContact,
                        EnterpriseDO::getContactPhone,
                        EnterpriseDO::getProvinceName,
                        EnterpriseDO::getCityName,
                        EnterpriseDO::getDistrictName,
                        EnterpriseDO::getType,
                        EnterpriseDO::getDisabledFlag)
                .eq(EnterpriseDO::getDeletedFlag, 0)
                .like(StringUtils.hasText(query.getEnterpriseName()), EnterpriseDO::getEnterpriseName, query.getEnterpriseName())
                .like(StringUtils.hasText(query.getContact()), EnterpriseDO::getContact, query.getContact())
                .eq(query.getType() != null, EnterpriseDO::getType, query.getType())
                .eq(query.getDisabledFlag() != null, EnterpriseDO::getDisabledFlag, query.getDisabledFlag())
                .orderByDesc(EnterpriseDO::getCreateTime);
        return PageDTO.create(baseMapper.selectPage(page,wrapper),EnterpriseListVO::new);
    }

    /**
     * 获取企业详情
     * @param enterpriseId 企业id
     * @return
     */
    @Override
    public EnterpriseDetailVO queryEnterpriseDetail(Long enterpriseId) {
        EnterpriseDO enterpriseDO = baseMapper.selectDetailById(enterpriseId);
        if(enterpriseDO==null){
            return null;
        }
        EnterpriseDetailVO enterpriseDetailVO = new EnterpriseDetailVO();
        BeanUtil.copyProperties(enterpriseDO,enterpriseDetailVO);
        return enterpriseDetailVO;
    }

    /**
     * 新增企业
     * @param addDTO 新增企业数据
     * @return
     */
    //需要事务控制
    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addEnterprise(EnterpriseAddDTO addDTO) {
        // 判重
        EnterpriseDO duplicate = baseMapper.selectDuplicate(addDTO.getEnterpriseName(),
                addDTO.getUnifiedSocialCreditCode());
        if (duplicate != null) {
            if (duplicate.getUnifiedSocialCreditCode().equals(addDTO.getUnifiedSocialCreditCode())) {
                throw new IllegalArgumentException("统一社会信用码已经存在！");
            }
            throw new IllegalArgumentException("企业名称已存在！");
        }
        // 先取登录人，取不到直接拒绝，避免审计字段写 0
        UserDTO currentUser = getCurrentUser();
        if (currentUser == null || !StringUtils.hasText(currentUser.getId())) {
            throw new IllegalArgumentException("未获取到登录人信息，请重新登录后再试");
        }
        long operatorId = parseUserId(currentUser);
        // DTO -> DO
        EnterpriseDO enterprise = new EnterpriseDO();
        BeanUtil.copyProperties(addDTO, enterprise);
        enterprise.setDisabledFlag(0);
        enterprise.setDeletedFlag(0);
        enterprise.setCreateUserId(operatorId);
        enterprise.setCreateUserName(currentUser.getUsername());
        fillAreaNames(enterprise);
        baseMapper.insert(enterprise);
        // 同事务写操作日志，操作人与主表保持一致
        enterpriseMapper.insertAddLog(IdWorker.getId(),
                operatorId,
                currentUser.getUsername(),
                enterprise.getEnterpriseId(),
                LOG_MODULE,
                "新增企业：" + enterprise.getEnterpriseName(),
                maskAccessKey(JSONUtil.toJsonStr(addDTO)));
        return enterprise.getEnterpriseId();
    }


    /**
     * 校验省市区编码并回填名称，三者要么全空、要么全填且层级关系正确
     * @param enterprise  待新增的企业数据
     */
    private void fillAreaNames(EnterpriseDO enterprise) {
        String province = enterprise.getProvince();
        String city = enterprise.getCity();
        String district = enterprise.getDistrict();
        if (!StringUtils.hasText(province) && !StringUtils.hasText(city) && !StringUtils.hasText(district)) {
            return;
        }
        if (!StringUtils.hasText(province) || !StringUtils.hasText(city) || !StringUtils.hasText(district)) {
            throw new IllegalArgumentException("省市区必须同时选择");
        }
        List<Long> codes = new ArrayList<>(3);
        codes.add(parseAreaCode(province));
        codes.add(parseAreaCode(city));
        codes.add(parseAreaCode(district));
        Map<Long, AreaDO> areaMap = enterpriseMapper.selectByCodes(codes).stream()
                .collect(Collectors.toMap(AreaDO::getAreaCode, Function.identity()));
        AreaDO provinceArea = areaMap.get(codes.get(0));
        AreaDO cityArea = areaMap.get(codes.get(1));
        AreaDO districtArea = areaMap.get(codes.get(2));
        if (provinceArea == null || provinceArea.getDepth() != 1) {
            throw new IllegalArgumentException("省份编码不合法");
        }
        if (cityArea == null || cityArea.getDepth() != 2
                || !provinceArea.getAreaCode().equals(cityArea.getParentCode())) {
            throw new IllegalArgumentException("城市编码不合法");
        }
        if (districtArea == null || districtArea.getDepth() != 3
                || !cityArea.getAreaCode().equals(districtArea.getParentCode())) {
            throw new IllegalArgumentException("区县编码不合法");
        }
        enterprise.setProvinceName(provinceArea.getAreaName());
        enterprise.setCityName(cityArea.getAreaName());
        enterprise.setDistrictName(districtArea.getAreaName());
    }

    /**
     * 地区编码转为整型，非数字直接判定为不合法
     * @param code 地区编码
     * @return 整型地区编码
     */
    private Long parseAreaCode(String code) {
        try {
            return Long.valueOf(code);
        } catch (NumberFormatException e) {
            throw new IllegalArgumentException("地区编码不合法");
        }
    }


    /**
     * 获取当前登陆人，未登录或解析失败返回null
     * @return  当前登陆人信息
     */
    private UserDTO getCurrentUser(){
        try{
            return userHolder.getCurrentUser();
        }catch (Exception e){
            return null;
        }
    }

    /**
     * 登录人编号转为长整型，格式不对直接拒绝
     * @param currentUser 当前登录人
     * @return 登录人ID
     */
    private long parseUserId(UserDTO currentUser) {
        if(currentUser==null||!StringUtils.hasText(currentUser.getId())){
            throw new IllegalArgumentException("未获取到登陆人信息，请重新登陆后再试");
        }
        try {
            return Long.parseLong(currentUser.getId());
        } catch (NumberFormatException e) {
            throw new IllegalArgumentException("登录人编号格式不正确");
        }
    }

    /**
     * 日志参数中的访问密钥脱敏
     * @param paramJson 请求参数JSON
     * @return 脱敏后的JSON
     */
    private String maskAccessKey(String paramJson) {
        return paramJson.replaceAll("(\"accessKey\"\\s*:\\s*\")[^\"]*(\")", "$1****$2");
    }



    public JsonVO<Boolean> update(Long id, EnterpriseUpdateDTO dto) {
        if (dto.getVersion() != null) {
            return JsonVO.fail("当前企业接口尚不支持版本校验");
        }
        if (duplicate(id, dto.getEnterpriseName(), dto.getUnifiedSocialCreditCode())) {
            return JsonVO.fail("企业名称或统一社会信用代码已存在");
        }
        EnterpriseDO changes = new EnterpriseDO();
        BeanUtils.copyProperties(dto, changes);
        if (!resolveAreaNames(changes)) {
            return JsonVO.fail("省、市或区县编码无效");
        }
        changes.setUpdateTime(LocalDateTime.now());
        return writeResult(enterpriseMapper.update(changes, active().eq(EnterpriseDO::getEnterpriseId, id)));
    }

    public JsonVO<Boolean> remove(Long id) {
        if (enterpriseMapper.softDeleteWithoutBusiness(id) == 1) {
            return JsonVO.success(true);
        }
        EnterpriseDO enterprise = enterpriseMapper.selectOne(Wrappers.<EnterpriseDO>lambdaQuery()
                .select(EnterpriseDO::getDeletedFlag, EnterpriseDO::getDisabledFlag)
                .eq(EnterpriseDO::getEnterpriseId, id));
        if (enterprise == null) {
            return JsonVO.fail("企业不存在");
        }
        if (Integer.valueOf(1).equals(enterprise.getDeletedFlag())) {
            return JsonVO.success(true);
        }
        if (!Integer.valueOf(1).equals(enterprise.getDisabledFlag())) {
            return JsonVO.fail("请先禁用企业再删除");
        }
        return JsonVO.fail("企业有关联业务记录或状态已变化，无法删除");
    }

    public JsonVO<Boolean> updateStatus(Long id, Integer disabledFlag, Long version) {
        if (version != null) {
            return JsonVO.fail("当前企业接口尚不支持版本校验");
        }
        EnterpriseDO changes = new EnterpriseDO();
        changes.setDisabledFlag(disabledFlag);
        changes.setUpdateTime(LocalDateTime.now());
        return writeResult(enterpriseMapper.update(changes, active().eq(EnterpriseDO::getEnterpriseId, id)));
    }

    private boolean resolveAreaNames(EnterpriseDO enterprise) {
        enterprise.setProvinceName(areaName(enterprise.getProvince(), 1));
        enterprise.setCityName(areaName(enterprise.getCity(), 2));
        enterprise.setDistrictName(areaName(enterprise.getDistrict(), 3));
        return (enterprise.getProvince() == null || enterprise.getProvinceName() != null)
                && (enterprise.getCity() == null || enterprise.getCityName() != null)
                && (enterprise.getDistrict() == null || enterprise.getDistrictName() != null);
    }

    private String areaName(String code, int depth) {
        if (code == null || !code.matches("[0-9]{1,10}")) {
            return null;
        }
        return enterpriseMapper.findAreaName(Long.parseLong(code), depth);
    }

    private boolean duplicate(Long id, String name, String creditCode) {
        LambdaQueryWrapper<EnterpriseDO> candidates = active().ne(id != null, EnterpriseDO::getEnterpriseId, id);
        return (name != null && enterpriseMapper.exists(candidates.clone().eq(EnterpriseDO::getEnterpriseName, name)))
                || (creditCode != null && enterpriseMapper.exists(candidates.eq(EnterpriseDO::getUnifiedSocialCreditCode, creditCode)));
    }

    private LambdaQueryWrapper<EnterpriseDO> active() {
        return Wrappers.<EnterpriseDO>lambdaQuery().eq(EnterpriseDO::getDeletedFlag, 0);
    }

    private JsonVO<Boolean> writeResult(int rows) {
        return rows == 1 ? JsonVO.success(true) : JsonVO.fail("企业不存在或已删除");
    }
}
