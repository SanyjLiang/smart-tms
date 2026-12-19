package com.zeroone.star.bizoffice.service.pic.impl;

import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.bizoffice.entity.pic.PicDO;
import com.zeroone.star.bizoffice.mapper.pic.PicMapper;
import com.zeroone.star.bizoffice.service.enterprise.EnterpriseAccessService;
import com.zeroone.star.bizoffice.service.pic.IPicService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicEnableDTO;
import com.zeroone.star.project.query.j4.bizoffice.pic.PicPageQuery;
import com.zeroone.star.project.vo.j4.bizoffice.pic.PicVO;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.http.HttpStatus;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;
import org.springframework.web.server.ResponseStatusException;

import java.time.LocalDateTime;
import java.util.Objects;

/**
 * <p>
 * 描述：APP轮播图片 服务实现类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author BMXB
 * @version 1.0.0
 */
@Slf4j
@Service
public class PicServiceImpl extends ServiceImpl<PicMapper, PicDO> implements IPicService {

    @Resource
    private MsPicMapper msPicMapper;

    @Resource
    private UserHolder userHolder;

    @Resource
    private EnterpriseAccessService enterpriseAccessService;

    /**
     * 获取轮播列表（条件+分页）
     *
     * @param query 投放类型、标题关键词及分页参数
     * @return 当前企业下符合条件的轮播图片分页数据
     */
    @Override
    public PageDTO<PicVO> queryPicPage(PicPageQuery query) {
        Long enterpriseId = enterpriseAccessService.getCurrentEnterpriseId();
        Page<PicDO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        Page<PicDO> result = page(page, Wrappers.<PicDO>lambdaQuery()
                .eq(PicDO::getEnterpriseId, enterpriseId)
                .eq(query.getType() != null, PicDO::getType, query.getType())
                .like(StringUtils.hasText(query.getTitle()), PicDO::getTitle, query.getTitle())
                // 排序号升序即轮播展示顺序，同序时新添加的排在前面
                .orderByAsc(PicDO::getSeq)
                .orderByDesc(PicDO::getCreateTime));
        return PageDTO.create(result, msPicMapper::picDOToPicVO);
    }

    /**
     * 添加轮播图片
     *
     * @param dto 轮播图片新增数据
     * @return 新增记录的主键ID，新增失败返回 null
     */
    @Override
    public Long addPic(PicAddDTO dto) {
        Long enterpriseId = enterpriseAccessService.getCurrentEnterpriseId();
        PicDO pic = msPicMapper.picAddDtoToPicDO(dto);
        if (pic == null) {
            return null;
        }
        pic.setEnterpriseId(enterpriseId);
        // 排序号不传默认 0
        if (pic.getSeq() == null) {
            pic.setSeq(0);
        }
        // 有效时间不传默认当前时间至一个月后，以生效后的开始时间为基准避免区间不衔接
        if (pic.getStartTime() == null) {
            pic.setStartTime(LocalDateTime.now());
        }
        if (pic.getEndTime() == null) {
            pic.setEndTime(pic.getStartTime().plusMonths(1));
        }
        // 新建记录默认启用，启停用改由启用/禁用接口控制
        pic.setEnableFlag((byte) 1);
        fillCreateUser(pic);
        if (!save(pic)) {
            log.warn("添加轮播失败：title={}", dto.getTitle());
            return null;
        }
        return pic.getPicId();
    }

    /**
     * 修改轮播图片
     *
     * @param dto 轮播图片修改数据
     * @return 是否修改成功，记录不存在或不属于当前企业时返回 false
     */
    @Override
    public boolean modifyPic(PicDTO dto) {
        Long enterpriseId = enterpriseAccessService.getCurrentEnterpriseId();
        PicDO existing = getById(dto.getPicId());
        if (existing == null) {
            log.warn("修改轮播失败：picId={} 不存在", dto.getPicId());
            return false;
        }
        if (!Objects.equals(existing.getEnterpriseId(), enterpriseId)) {
            throw new ResponseStatusException(HttpStatus.FORBIDDEN, "无权修改其他企业的轮播图片");
        }
        // 起止时间可能只传一个，需要与库里的原值组合后再校验区间
        LocalDateTime startTime = dto.getStartTime() != null ? dto.getStartTime() : existing.getStartTime();
        LocalDateTime endTime = dto.getEndTime() != null ? dto.getEndTime() : existing.getEndTime();
        if (startTime != null && endTime != null && startTime.isAfter(endTime)) {
            throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "开始有效时间不得晚于结束有效时间");
        }
        return lambdaUpdate()
                .eq(PicDO::getPicId, dto.getPicId())
                .set(PicDO::getType, dto.getType())
                .set(PicDO::getTitle, dto.getTitle())
                .set(PicDO::getImgKey, dto.getImgKey())
                // 备注允许被清空，所以无条件覆盖
                .set(PicDO::getRemark, dto.getRemark())
                // 排序号与起止有效时间不传则保留原值
                .set(dto.getSeq() != null, PicDO::getSeq, dto.getSeq())
                .set(dto.getStartTime() != null, PicDO::getStartTime, dto.getStartTime())
                .set(dto.getEndTime() != null, PicDO::getEndTime, dto.getEndTime())
                .update();
    }

    /**
     * 启用/禁用轮播图片
     *
     * @param dto 轮播图片ID及目标启用状态
     * @return 是否操作成功
     */
    @Override
    public boolean updateEnable(PicEnableDTO dto) {
        PicDO pic = new PicDO();
        pic.setPicId(dto.getPicId());
        pic.setEnableFlag(dto.getEnableFlag() ? (byte) 1 : (byte) 0);
        return updateById(pic);
    }

    /**
     * 填充创建人信息，独立运行或未登录时使用系统默认值
     *
     * @param pic 待新增的轮播图片
     */
    private void fillCreateUser(PicDO pic) {
        long userId = 0L;
        String userName = "system";
        UserDTO currentUser = userHolder.getCurrentUser();
        if (currentUser != null) {
            if (StringUtils.hasText(currentUser.getId())) {
                try {
                    userId = Long.parseLong(currentUser.getId());
                } catch (NumberFormatException e) {
                    log.warn("当前用户ID不是合法数字：{}", currentUser.getId());
                }
            }
            if (StringUtils.hasText(currentUser.getUsername())) {
                userName = currentUser.getUsername();
            }
        }
        pic.setCreateUserId(userId);
        pic.setCreateUserName(userName);
    }
}
